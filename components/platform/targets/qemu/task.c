/**
 * @file
 * @brief Compose round-robin scheduling and native stacks on guest RAM pages.
 */
#include "targets/qemu/task.h"
#include "targets/qemu/stack.h"
#include "cnor/task/stack.h"
#include "cnor/scheduler.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief Shared observation buffer for both task entries.
 */
struct cnor_qemu_task_trace
{
    /**
     * @brief Task identifiers in execution order.
     */
    lh_usize_t events[CNOR_QEMU_TASK_EVENTS];
    /**
     * @brief Number of recorded intervals.
     */
    lh_usize_t count;
};
/**
 * @brief Alias for the scheduling observation buffer.
 */
typedef struct cnor_qemu_task_trace cnor_qemu_task_trace_t;

/**
 * @brief Per-task argument independent of the native context.
 */
struct cnor_qemu_task_argument
{
    /**
     * @brief Task identifier used in the trace and local counter.
     */
    lh_usize_t identifier;
    /**
     * @brief Low physical address of this task's distinct stack.
     */
    lh_uaddr_t base;
    /**
     * @brief Exclusive end of this task stack.
     */
    lh_uaddr_t end;
    /**
     * @brief Borrowed shared trace.
     */
    cnor_qemu_task_trace_t *trace;
};
/**
 * @brief Alias for the task argument.
 */
typedef struct cnor_qemu_task_argument cnor_qemu_task_argument_t;

/**
 * @brief Run one stackful task and yield between its intervals.
 * @param[in,out] context Per-task argument with expected stack range.
 * @param[in] control Borrowed cooperative controls.
 * @return true if local state, stack location and all yields are correct.
 */
static lh_bool_t
entry(void *context, const cnor_task_control_t *control)
{
    cnor_qemu_task_argument_t *argument = context;
    volatile lh_usize_t counter = argument->identifier;
    lh_uaddr_t local_address = (lh_uaddr_t)&counter;
    if (local_address < argument->base + sizeof(lh_u32_t) || local_address >= argument->end)
    {
        return lh_bool_false;
    }
    for (lh_usize_t interval = 0; interval < CNOR_QEMU_TASK_INTERVALS; ++interval)
    {
        if (counter != argument->identifier + interval ||
            argument->trace->count == CNOR_QEMU_TASK_EVENTS)
        {
            return lh_bool_false;
        }
        argument->trace->events[argument->trace->count++] = argument->identifier;
        if (interval + 1u < CNOR_QEMU_TASK_INTERVALS)
        {
            ++counter;
            if (!control->yield(control->context))
            {
                return lh_bool_false;
            }
        }
    }
    return lh_bool_true;
}

lh_bool_t
cnor_qemu_task_probe(cnor_physical_t *physical, const cnor_stack_backend_t *backend,
                     void *const *task_contexts, void *const *host_contexts)
{
    if (!physical || !backend || !task_contexts || !host_contexts)
    {
        return lh_bool_false;
    }
    cnor_qemu_stack_t stacks[CNOR_QEMU_TASK_COUNT];
    cnor_stack_task_t tasks[CNOR_QEMU_TASK_COUNT];
    cnor_qemu_task_argument_t arguments[CNOR_QEMU_TASK_COUNT];
    cnor_task_slot_t slots[CNOR_QEMU_TASK_COUNT];
    cnor_qemu_task_trace_t trace;
    trace.count = 0;
    cnor_scheduler_t scheduler;
    lh_bool_t ok = cnor_scheduler_init(&scheduler, slots, CNOR_QEMU_TASK_COUNT);
    lh_usize_t allocated = 0;
    while (ok && allocated < CNOR_QEMU_TASK_COUNT)
    {
        lh_usize_t i = allocated;
        if (!cnor_qemu_stack_acquire(physical, &stacks[i]))
        {
            ok = lh_bool_false;
            break;
        }
        ++allocated;
        lh_uaddr_t base = (lh_uaddr_t)stacks[i].frame;
        arguments[i].identifier = i;
        arguments[i].base = base;
        arguments[i].end = (lh_uaddr_t)stacks[i].data + stacks[i].size;
        arguments[i].trace = &trace;
        ok = cnor_stack_task_init(&tasks[i], backend, task_contexts[i], host_contexts[i],
                                  stacks[i].data, stacks[i].size, entry, &arguments[i]) &&
             cnor_scheduler_add(&scheduler, cnor_stack_task_resume, &tasks[i]);
    }

    for (lh_usize_t i = 0; ok && i < CNOR_QEMU_TASK_EVENTS; ++i)
    {
        ok = cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS;
    }
    ok = ok && cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE &&
         trace.count == CNOR_QEMU_TASK_EVENTS;
    for (lh_usize_t i = 0; ok && i < CNOR_QEMU_TASK_EVENTS; ++i)
    {
        ok = trace.events[i] == i % CNOR_QEMU_TASK_COUNT;
    }
    for (lh_usize_t i = 0; i < allocated; ++i)
    {
        if (ok)
        {
            ok = slots[i].status == CNOR_TASK_COMPLETE;
        }
        if (!cnor_qemu_stack_release(physical, &stacks[i]))
        {
            ok = lh_bool_false;
        }
    }
    return ok;
}
