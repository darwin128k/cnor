/**
 * @file
 * @brief Compose task sleep notifications with the actual timer and idle boundary.
 */
#include "targets/qemu/sleep.h"
#include "targets/qemu/stack.h"
#include "cnor/scheduler.h"
#include "cnor/time/deadline.h"
#include "cnor/task/sleep.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Shared logical deadline clock and completion observations.
 */
struct cnor_qemu_sleep_clock
{
    /**
     * @brief Monotonic logical tick queue.
     */
    cnor_deadline_queue_t queue;
    /**
     * @brief IRQ advancement failure flag.
     */
    volatile lh_bool_t failed;
    /**
     * @brief Number of completed tasks.
     */
    lh_usize_t completed;
};
/**
 * @brief Alias for the shared deadline clock.
 */
typedef struct cnor_qemu_sleep_clock cnor_qemu_sleep_clock_t;

/**
 * @brief Per-task descriptor and requested timed delay.
 */
struct cnor_qemu_sleep_task
{
    /**
     * @brief Portable task-owned sleep composition.
     */
    cnor_sleep_t sleep;
    /**
     * @brief Borrowed completion observations.
     */
    cnor_qemu_sleep_clock_t *clock;
    /**
     * @brief Borrowed native IRQ mask controls.
     */
    const cnor_irq_mask_backend_t *mask;
    /**
     * @brief Requested nonzero delay in delivered ticks.
     */
    lh_u64_t delay;
    /**
     * @brief Expected completion order.
     */
    lh_usize_t order;
};
/**
 * @brief Alias for task-local sleep arguments.
 */
typedef struct cnor_qemu_sleep_task cnor_qemu_sleep_task_t;

/**
 * @brief Advance logical time after a hardware IRQ has been acknowledged.
 * @param[in,out] context Shared deadline clock.
 */
static void
tick(void *context)
{
    cnor_qemu_sleep_clock_t *clock = context;
    if (!cnor_deadline_advance(&clock->queue, 1u))
    {
        clock->failed = lh_bool_true;
    }
}

/**
 * @brief Arm, wait and verify that the wake was not premature.
 * @param[in,out] context Per-task sleep descriptor.
 * @param[in] control Portable event wait controls.
 * @return true on exact logical expiration and successful task continuation.
 */
static lh_bool_t
entry(void *context, const cnor_task_control_t *control)
{
    cnor_qemu_sleep_task_t *task = context;
    if (!control->wait)
    {
        return lh_bool_false;
    }
    task->mask->disable();
    lh_bool_t ok = cnor_sleep_arm(&task->sleep, task->delay);
    task->mask->enable();
    if (!ok || !control->wait(control->context, &task->sleep.event))
    {
        return lh_bool_false;
    }
    task->mask->disable();
    ok = cnor_sleep_finish(&task->sleep) &&
         task->sleep.fired - task->sleep.started == task->delay &&
         task->clock->completed == task->order;
    if (ok)
    {
        ++task->clock->completed;
    }
    task->mask->enable();
    return ok;
}

lh_bool_t
cnor_qemu_sleep_probe(cnor_physical_t *physical, const cnor_qemu_runtime_t *runtime)
{
    if (!physical || !runtime || !runtime->mask || !runtime->idle || !runtime->attach ||
        !runtime->detach || runtime->mask->enabled())
    {
        return lh_bool_false;
    }
    lh_u64_t delays[] = {CNOR_QEMU_SLEEP_SHORT, CNOR_QEMU_SLEEP_LONG};
    cnor_qemu_stack_t stacks[sizeof(delays) / sizeof(delays[0])];
    cnor_preempt_task_t tasks[sizeof(delays) / sizeof(delays[0])];
    cnor_qemu_sleep_task_t arguments[sizeof(delays) / sizeof(delays[0])];
    cnor_task_slot_t slots[sizeof(delays) / sizeof(delays[0])];
    cnor_deadline_slot_t alarms[sizeof(delays) / sizeof(delays[0])];
    cnor_preempt_session_t session;
    cnor_scheduler_t scheduler;
    cnor_qemu_sleep_clock_t clock;
    clock.failed = lh_bool_false;
    clock.completed = 0;
    lh_bool_t ok =
        cnor_deadline_init(&clock.queue, alarms, sizeof(alarms) / sizeof(alarms[0]), 0) &&
        cnor_scheduler_init(&scheduler, slots, sizeof(slots) / sizeof(slots[0])) &&
        cnor_preempt_init(&session, runtime->mask, CNOR_QEMU_PREEMPT_TICKS);
    lh_usize_t allocated = 0;
    while (ok && allocated < sizeof(delays) / sizeof(delays[0]))
    {
        lh_usize_t i = allocated;
        if (!cnor_qemu_stack_acquire(physical, &stacks[i]))
        {
            ok = lh_bool_false;
            break;
        }
        ++allocated;
        arguments[i].clock = &clock;
        arguments[i].mask = runtime->mask;
        arguments[i].delay = delays[i];
        arguments[i].order = i;
        ok = cnor_sleep_init(&arguments[i].sleep, &clock.queue, &scheduler) &&
             cnor_preempt_task_init(&tasks[i], &session, runtime->stack, runtime->tasks[i],
                                    runtime->hosts[i], stacks[i].data, stacks[i].size, entry,
                                    &arguments[i]) &&
             cnor_preempt_bind_wait(&tasks[i], &scheduler) &&
             cnor_scheduler_add(&scheduler, cnor_preempt_resume, &tasks[i]);
    }

    lh_bool_t attached = ok && runtime->attach(tick, &clock);
    ok = attached;
    lh_bool_t idle = lh_bool_false;
    unsigned idle_waits = 0;
    for (lh_usize_t i = 0; ok && i < CNOR_QEMU_SLEEP_MAX_STEPS; ++i)
    {
        cnor_scheduler_result_t result = cnor_scheduler_step(&scheduler);
        if (runtime->mask->enabled())
        {
            runtime->mask->disable();
            ok = lh_bool_false;
            break;
        }
        if (result == CNOR_SCHEDULER_IDLE)
        {
            idle = lh_bool_true;
            break;
        }
        if (result == CNOR_SCHEDULER_WAITING)
        {
            ++idle_waits;
            runtime->idle();
        }
        ok = result != CNOR_SCHEDULER_FAILURE && !clock.failed && !runtime->mask->enabled();
        if (runtime->mask->enabled())
        {
            runtime->mask->disable();
        }
    }
    if (attached)
    {
        runtime->detach();
    }
    ok = ok && idle && idle_waits && clock.completed == sizeof(delays) / sizeof(delays[0]);
    for (lh_usize_t i = 0; i < allocated; ++i)
    {
        if (ok)
        {
            ok = slots[i].status == CNOR_TASK_COMPLETE && !arguments[i].sleep.outstanding;
        }
        if (!cnor_qemu_stack_release(physical, &stacks[i]))
        {
            ok = lh_bool_false;
        }
    }
    return ok;
}
