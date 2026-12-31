/**
 * @file
 * @brief Exercise a serialized wait transition and an interrupt-driven wake from HLT.
 */
#include "targets/qemu/wait.h"
#include "targets/qemu/stack.h"
#include "cnor/scheduler.h"
#include "cnor/event.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Shared wait demonstration state.
 */
struct cnor_qemu_wait
{
    /**
     * @brief Event signaled before the first task starts.
     */
    cnor_event_t early;
    /**
     * @brief Event signaled by the peer task.
     */
    cnor_event_t peer;
    /**
     * @brief Event signaled by a real completed timer IRQ.
     */
    cnor_event_t timer;
    /**
     * @brief Borrowed scheduler used by the IRQ hook.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Whether the idle path has armed the next timer notification.
     */
    volatile lh_bool_t armed;
    /**
     * @brief Whether the timer signal was delivered successfully.
     */
    volatile lh_bool_t delivered;
    /**
     * @brief Whether the first task has reached its peer wait.
     */
    lh_bool_t first_waiting;
    /**
     * @brief Whether the first task resumed after its peer signal.
     */
    lh_bool_t first_done;
    /**
     * @brief Whether the second task resumed after the timer signal.
     */
    lh_bool_t second_done;
};
/**
 * @brief Alias for demonstration state.
 */
typedef struct cnor_qemu_wait cnor_qemu_wait_t;

/**
 * @brief Consume the early event and block until the peer signals.
 * @param[in,out] context Shared wait test state.
 * @param[in] control Portable task controls with event operations enabled.
 * @return true only after both notifications and local-state checks succeed.
 */
static lh_bool_t
first_entry(void *context, const cnor_task_control_t *control)
{
    cnor_qemu_wait_t *state = context;
    volatile lh_u32_t local = CNOR_QEMU_WAIT_PATTERN_FIRST;
    if (!control->wait || !control->signal || !control->wait(control->context, &state->early))
    {
        return lh_bool_false;
    }
    state->first_waiting = lh_bool_true;
    if (!control->wait(control->context, &state->peer) || local != CNOR_QEMU_WAIT_PATTERN_FIRST)
    {
        return lh_bool_false;
    }
    state->first_done = lh_bool_true;
    return lh_bool_true;
}

/**
 * @brief Wake the peer then wait for the real timer notification.
 * @param[in,out] context Shared wait test state.
 * @param[in] control Portable task controls with event operations enabled.
 * @return true when the peer finishes and the timer wake resumes the task.
 */
static lh_bool_t
second_entry(void *context, const cnor_task_control_t *control)
{
    cnor_qemu_wait_t *state = context;
    volatile lh_u32_t local = CNOR_QEMU_WAIT_PATTERN_SECOND;
    if (!state->first_waiting || !control->signal || !control->wait ||
        !control->signal(control->context, &state->peer) ||
        !control->wait(control->context, &state->timer) || !state->first_done ||
        !state->delivered || local != CNOR_QEMU_WAIT_PATTERN_SECOND)
    {
        return lh_bool_false;
    }
    state->second_done = lh_bool_true;
    return lh_bool_true;
}

/**
 * @brief Wake an idle scheduler after the armed IRQ has been acknowledged.
 * @param[in,out] context Shared wait test state.
 */
static void
timer_wake(void *context)
{
    cnor_qemu_wait_t *state = context;
    if (state->armed)
    {
        state->delivered = cnor_scheduler_signal(state->scheduler, &state->timer);
        state->armed = lh_bool_false;
    }
}

lh_bool_t
cnor_qemu_wait_probe(cnor_physical_t *physical, const cnor_qemu_runtime_t *runtime)
{
    if (!physical || !runtime || !runtime->mask || !runtime->idle || !runtime->attach ||
        !runtime->detach || runtime->mask->enabled())
    {
        return lh_bool_false;
    }
    cnor_task_entry_fn_t entries[] = {first_entry, second_entry};
    cnor_qemu_stack_t stacks[sizeof(entries) / sizeof(entries[0])];
    cnor_preempt_task_t tasks[sizeof(entries) / sizeof(entries[0])];
    cnor_task_slot_t slots[sizeof(entries) / sizeof(entries[0])];
    cnor_preempt_session_t session;
    cnor_scheduler_t scheduler;
    cnor_qemu_wait_t state;
    state.scheduler = &scheduler;
    state.armed = lh_bool_false;
    state.delivered = lh_bool_false;
    state.first_waiting = lh_bool_false;
    state.first_done = lh_bool_false;
    state.second_done = lh_bool_false;
    lh_bool_t ok = cnor_event_init(&state.early) && cnor_event_init(&state.peer) &&
                   cnor_event_init(&state.timer) &&
                   cnor_scheduler_init(&scheduler, slots, sizeof(slots) / sizeof(slots[0])) &&
                   cnor_preempt_init(&session, runtime->mask, CNOR_QEMU_PREEMPT_TICKS) &&
                   cnor_scheduler_signal(&scheduler, &state.early);

    lh_usize_t allocated = 0;
    while (ok && allocated < sizeof(entries) / sizeof(entries[0]))
    {
        lh_usize_t i = allocated;
        if (!cnor_qemu_stack_acquire(physical, &stacks[i]))
        {
            ok = lh_bool_false;
            break;
        }
        ++allocated;
        ok = cnor_preempt_task_init(&tasks[i], &session, runtime->stack, runtime->tasks[i],
                                    runtime->hosts[i], stacks[i].data, stacks[i].size, entries[i],
                                    &state) &&
             cnor_preempt_bind_wait(&tasks[i], &scheduler) &&
             cnor_scheduler_add(&scheduler, cnor_preempt_resume, &tasks[i]);
    }

    lh_bool_t attached = ok && runtime->attach(timer_wake, &state);
    ok = attached && cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
         slots[0].status == CNOR_TASK_WAITING && state.first_waiting && !state.first_done &&
         cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
         slots[0].status == CNOR_TASK_READY && slots[1].status == CNOR_TASK_WAITING &&
         cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
         slots[0].status == CNOR_TASK_COMPLETE && state.first_done &&
         cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING && !runtime->mask->enabled();

    if (ok)
    {
        /* IRQs remain masked between the no-ready check and native idle boundary. */
        state.armed = lh_bool_true;
        for (lh_usize_t i = 0; state.armed && i < CNOR_QEMU_WAIT_MAX_IDLE; ++i)
        {
            runtime->idle();
            if (runtime->mask->enabled())
            {
                runtime->mask->disable();
                ok = lh_bool_false;
                break;
            }
        }
        ok = ok && state.delivered && !state.armed && slots[1].status == CNOR_TASK_READY &&
             cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
             slots[1].status == CNOR_TASK_COMPLETE && state.second_done &&
             cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE;
    }
    if (attached)
    {
        runtime->detach();
    }
    for (lh_usize_t i = 0; i < allocated; ++i)
    {
        if (!cnor_qemu_stack_release(physical, &stacks[i]))
        {
            ok = lh_bool_false;
        }
    }
    return ok;
}
