/**
 * @file
 * @brief Compose task sleep notifications with the actual timer and idle boundary.
 */
#include "targets/x86/multiboot/sleep.h"
#include "targets/qemu/stack.h"
#include "targets/x86/multiboot/layout.h"
#include "adapters/hardware/x86/irq/pic.h"
#include "adapters/hardware/x86/interrupt/mask.h"
#include "cnor/task/preempt.h"
#include "adapters/hardware/x86/task/context.h"
#include "adapters/hardware/x86/interrupt/mask.h"
#include "targets/qemu/preempt.h"
#include "cnor/scheduler.h"
#include "cnor/time/deadline.h"
#include "cnor/task/sleep.h"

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
    volatile bool failed;
    /**
     * @brief Number of completed tasks.
     */
    size_t completed;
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
     * @brief Requested nonzero delay in delivered ticks.
     */
    uint64_t delay;
    /**
     * @brief Expected completion order.
     */
    size_t order;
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
        clock->failed = true;
    }
}

/**
 * @brief Arm, wait and verify that the wake was not premature.
 * @param[in,out] context Per-task sleep descriptor.
 * @param[in] control Portable event wait controls.
 * @return true on exact logical expiration and successful task continuation.
 */
static bool
entry(void *context, const cnor_task_control_t *control)
{
    cnor_qemu_sleep_task_t *task = context;
    if (!control->wait)
    {
        return false;
    }
    cnor_x86_interrupt_disable();
    bool ok = cnor_sleep_arm(&task->sleep, task->delay);
    cnor_x86_interrupt_enable();
    if (!ok || !control->wait(control->context, &task->sleep.event))
    {
        return false;
    }
    cnor_x86_interrupt_disable();
    ok = cnor_sleep_finish(&task->sleep) &&
         task->sleep.fired - task->sleep.started == task->delay &&
         task->clock->completed == task->order;
    if (ok)
    {
        ++task->clock->completed;
    }
    cnor_x86_interrupt_enable();
    return ok;
}

bool
cnor_qemu_sleep_test(cnor_physical_t *physical)
{
    uint64_t delays[] = {CNOR_QEMU_SLEEP_SHORT, CNOR_QEMU_SLEEP_LONG};
    cnor_qemu_stack_t stacks[sizeof(delays) / sizeof(delays[0])];
    cnor_preempt_task_t tasks[sizeof(delays) / sizeof(delays[0])];
    cnor_x86_context_t native_tasks[sizeof(delays) / sizeof(delays[0])];
    cnor_x86_context_t native_hosts[sizeof(delays) / sizeof(delays[0])];
    cnor_qemu_sleep_task_t arguments[sizeof(delays) / sizeof(delays[0])];
    cnor_task_slot_t slots[sizeof(delays) / sizeof(delays[0])];
    cnor_deadline_slot_t alarms[sizeof(delays) / sizeof(delays[0])];
    cnor_preempt_session_t session;
    cnor_scheduler_t scheduler;
    cnor_qemu_sleep_clock_t clock;
    clock.failed = false;
    clock.completed = 0;
    bool ok = cnor_deadline_init(&clock.queue, alarms, sizeof(alarms) / sizeof(alarms[0]), 0) &&
              cnor_scheduler_init(&scheduler, slots, sizeof(slots) / sizeof(slots[0])) &&
              cnor_preempt_init(&session, &cnor_x86_irq_mask_backend, CNOR_QEMU_PREEMPT_TICKS);
    size_t allocated = 0;
    while (ok && allocated < sizeof(delays) / sizeof(delays[0]))
    {
        size_t i = allocated;
        if (!cnor_qemu_stack_acquire(physical, &stacks[i]))
        {
            ok = false;
            break;
        }
        ++allocated;
        arguments[i].clock = &clock;
        arguments[i].delay = delays[i];
        arguments[i].order = i;
        ok = cnor_sleep_init(&arguments[i].sleep, &clock.queue, &scheduler) &&
             cnor_preempt_task_init(&tasks[i], &session, &cnor_x86_stack_backend, &native_tasks[i],
                                    &native_hosts[i], stacks[i].data, stacks[i].size, entry,
                                    &arguments[i]) &&
             cnor_preempt_bind_wait(&tasks[i], &scheduler) &&
             cnor_scheduler_add(&scheduler, cnor_preempt_resume, &tasks[i]);
    }

    bool attached = ok && cnor_x86_pic_post_attach(tick, &clock);
    ok = attached;
    bool idle = false;
    unsigned idle_waits = 0;
    for (size_t i = 0; ok && i < CNOR_QEMU_SLEEP_MAX_STEPS; ++i)
    {
        cnor_scheduler_result_t result = cnor_scheduler_step(&scheduler);
        if (result == CNOR_SCHEDULER_IDLE)
        {
            idle = true;
            break;
        }
        if (result == CNOR_SCHEDULER_WAITING)
        {
            ++idle_waits;
            cnor_x86_irq_wait();
        }
        ok = result != CNOR_SCHEDULER_FAILURE && !clock.failed;
    }
    if (attached)
    {
        cnor_x86_pic_post_detach();
    }
    ok = ok && idle && idle_waits && clock.completed == sizeof(delays) / sizeof(delays[0]);
    for (size_t i = 0; i < allocated; ++i)
    {
        if (ok)
        {
            ok = slots[i].status == CNOR_TASK_COMPLETE && !arguments[i].sleep.outstanding;
        }
        if (!cnor_qemu_stack_release(physical, &stacks[i]))
        {
            ok = false;
        }
    }
    return ok;
}
