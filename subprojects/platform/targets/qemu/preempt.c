/**
 * @file
 * @brief Demonstrate interrupt-driven task switching without cooperative yields.
 */
#include "targets/qemu/preempt.h"
#include "targets/qemu/stack.h"
#include "targets/qemu/task.h"
#include "cnor/scheduler.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Single-CPU shared rendezvous observations.
 *
 * Each task is the sole writer of its own aligned progress word. Volatile
 * makes another task's updates observable after an asynchronous suspension.
 */
struct cnor_qemu_preempt_trace
{
    /**
     * @brief Progress reached by each independently executing task.
     */
    volatile uint32_t progress[CNOR_QEMU_TASK_COUNT];
};
/**
 * @brief Alias for the shared rendezvous observations.
 */
typedef struct cnor_qemu_preempt_trace cnor_qemu_preempt_trace_t;

/**
 * @brief Context for one task that depends on its peer.
 */
struct cnor_qemu_preempt_argument
{
    /**
     * @brief Index of the current task.
     */
    size_t index;
    /**
     * @brief Low physical address of its guarded stack page.
     */
    uintptr_t base;
    /**
     * @brief Exclusive end of the task stack.
     */
    uintptr_t end;
    /**
     * @brief Borrowed normal IRQ mask operations.
     */
    const cnor_irq_mask_backend_t *mask;
    /**
     * @brief Shared rendezvous state.
     */
    cnor_qemu_preempt_trace_t *trace;
};
/**
 * @brief Alias for the task argument.
 */
typedef struct cnor_qemu_preempt_argument cnor_qemu_preempt_argument_t;

/**
 * @brief Perform rendezvous rounds without a yield or blocking API.
 * @param[in,out] context Per-task state and peer observations.
 * @param[in] control Unused cooperative controls; deliberately never called.
 * @return true if local stack state survives and the peer makes progress.
 */
static bool
entry(void *context, const cnor_task_control_t *control)
{
    (void)control;
    cnor_qemu_preempt_argument_t *argument = context;
    size_t peer = (argument->index + 1u) % CNOR_QEMU_TASK_COUNT;
    volatile uint32_t local = 0;
    uintptr_t address = (uintptr_t)&local;
    if (address < argument->base + sizeof(uint32_t) || address >= argument->end ||
        !argument->mask->enabled())
    {
        return false;
    }
    for (uint32_t round = 1u; round <= CNOR_QEMU_PREEMPT_ROUNDS; ++round)
    {
        local = round;
        argument->trace->progress[argument->index] = round;
        while (argument->trace->progress[peer] < round)
        {
            /* Deliberately busy: the peer cannot run without an actual interruption. */
            if (local != round)
            {
                return false;
            }
        }
        if (local != round)
        {
            return false;
        }
    }
    return true;
}

bool
cnor_qemu_preempt_probe(cnor_physical_t *physical, const cnor_stack_backend_t *backend,
                        const cnor_irq_mask_backend_t *mask, void *const *task_contexts,
                        void *const *host_contexts, cnor_qemu_hook_attach_fn_t attach,
                        cnor_qemu_hook_detach_fn_t detach)
{
    if (!physical || !backend || !mask || !task_contexts || !host_contexts || !attach || !detach)
    {
        return false;
    }
    cnor_qemu_stack_t stacks[CNOR_QEMU_TASK_COUNT];
    cnor_preempt_task_t tasks[CNOR_QEMU_TASK_COUNT];
    cnor_qemu_preempt_argument_t arguments[CNOR_QEMU_TASK_COUNT];
    cnor_task_slot_t slots[CNOR_QEMU_TASK_COUNT];
    cnor_qemu_preempt_trace_t trace;
    cnor_preempt_session_t session;
    cnor_scheduler_t scheduler;
    bool ok = cnor_preempt_init(&session, mask, CNOR_QEMU_PREEMPT_TICKS) &&
              cnor_scheduler_init(&scheduler, slots, CNOR_QEMU_TASK_COUNT);
    size_t allocated = 0;
    while (ok && allocated < CNOR_QEMU_TASK_COUNT)
    {
        size_t i = allocated;
        if (!cnor_qemu_stack_acquire(physical, &stacks[i]))
        {
            ok = false;
            break;
        }
        ++allocated;
        trace.progress[i] = 0;
        arguments[i].index = i;
        arguments[i].base = (uintptr_t)stacks[i].frame;
        arguments[i].end = (uintptr_t)stacks[i].data + stacks[i].size;
        arguments[i].mask = mask;
        arguments[i].trace = &trace;
        ok =
            cnor_preempt_task_init(&tasks[i], &session, backend, task_contexts[i], host_contexts[i],
                                   stacks[i].data, stacks[i].size, entry, &arguments[i]) &&
            cnor_scheduler_add(&scheduler, cnor_preempt_resume, &tasks[i]);
    }

    bool attached = ok && attach(cnor_preempt_tick, &session);
    ok = attached;
    bool idle = false;
    for (size_t i = 0; ok && i < CNOR_QEMU_PREEMPT_MAX_STEPS; ++i)
    {
        cnor_scheduler_result_t result = cnor_scheduler_step(&scheduler);
        if (mask->enabled())
        {
            mask->disable();
            ok = false;
            break;
        }
        if (result == CNOR_SCHEDULER_IDLE)
        {
            idle = true;
            break;
        }
        ok = result == CNOR_SCHEDULER_PROGRESS;
    }
    if (attached)
    {
        detach();
    }
    ok = ok && idle && !session.failed && !session.current;
    for (size_t i = 0; i < allocated; ++i)
    {
        if (ok)
        {
            ok = slots[i].status == CNOR_TASK_COMPLETE && tasks[i].preemptions &&
                 trace.progress[i] == CNOR_QEMU_PREEMPT_ROUNDS;
        }
        if (!cnor_qemu_stack_release(physical, &stacks[i]))
        {
            ok = false;
        }
    }
    return ok;
}
