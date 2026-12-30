/**
 * @file
 * @brief Compose round-robin scheduling and native stacks on guest RAM pages.
 */
#include "targets/qemu/task.h"
#include "targets/qemu/stack.h"
#include "cnor/task/stack.h"
#include "cnor/scheduler.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Shared observation buffer for both task entries.
 */
struct cnor_qemu_task_trace
{
    /**
     * @brief Task identifiers in execution order.
     */
    cnor_size_t events[CNOR_QEMU_TASK_EVENTS];
    /**
     * @brief Number of recorded intervals.
     */
    cnor_size_t count;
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
    cnor_size_t identifier;
    /**
     * @brief Low physical address of this task's distinct stack.
     */
    cnor_uintptr_t base;
    /**
     * @brief Exclusive end of this task stack.
     */
    cnor_uintptr_t end;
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
static cnor_bool_t
entry(void *context, const cnor_task_control_t *control)
{
    cnor_qemu_task_argument_t *argument = context;
    volatile cnor_size_t counter = argument->identifier;
    cnor_uintptr_t local_address = (cnor_uintptr_t)&counter;
    if (local_address < argument->base + sizeof(cnor_uint32_t) || local_address >= argument->end)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t interval = 0; interval < CNOR_QEMU_TASK_INTERVALS; ++interval)
    {
        if (counter != argument->identifier + interval ||
            argument->trace->count == CNOR_QEMU_TASK_EVENTS)
        {
            return CNOR_FALSE;
        }
        argument->trace->events[argument->trace->count++] = argument->identifier;
        if (interval + 1u < CNOR_QEMU_TASK_INTERVALS)
        {
            ++counter;
            if (!control->yield(control->context))
            {
                return CNOR_FALSE;
            }
        }
    }
    return CNOR_TRUE;
}

cnor_bool_t
cnor_qemu_task_probe(cnor_physical_t *physical, const cnor_stack_backend_t *backend,
                     void *const *task_contexts, void *const *host_contexts)
{
    if (!physical || !backend || !task_contexts || !host_contexts)
    {
        return CNOR_FALSE;
    }
    cnor_qemu_stack_t stacks[CNOR_QEMU_TASK_COUNT];
    cnor_stack_task_t tasks[CNOR_QEMU_TASK_COUNT];
    cnor_qemu_task_argument_t arguments[CNOR_QEMU_TASK_COUNT];
    cnor_task_slot_t slots[CNOR_QEMU_TASK_COUNT];
    cnor_qemu_task_trace_t trace;
    trace.count = 0;
    cnor_scheduler_t scheduler;
    cnor_bool_t ok = cnor_scheduler_init(&scheduler, slots, CNOR_QEMU_TASK_COUNT);
    cnor_size_t allocated = 0;
    while (ok && allocated < CNOR_QEMU_TASK_COUNT)
    {
        cnor_size_t i = allocated;
        if (!cnor_qemu_stack_acquire(physical, &stacks[i]))
        {
            ok = CNOR_FALSE;
            break;
        }
        ++allocated;
        cnor_uintptr_t base = (cnor_uintptr_t)stacks[i].frame;
        arguments[i].identifier = i;
        arguments[i].base = base;
        arguments[i].end = (cnor_uintptr_t)stacks[i].data + stacks[i].size;
        arguments[i].trace = &trace;
        ok = cnor_stack_task_init(&tasks[i], backend, task_contexts[i], host_contexts[i],
                                  stacks[i].data, stacks[i].size, entry, &arguments[i]) &&
             cnor_scheduler_add(&scheduler, cnor_stack_task_resume, &tasks[i]);
    }

    for (cnor_size_t i = 0; ok && i < CNOR_QEMU_TASK_EVENTS; ++i)
    {
        ok = cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS;
    }
    ok = ok && cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE &&
         trace.count == CNOR_QEMU_TASK_EVENTS;
    for (cnor_size_t i = 0; ok && i < CNOR_QEMU_TASK_EVENTS; ++i)
    {
        ok = trace.events[i] == i % CNOR_QEMU_TASK_COUNT;
    }
    for (cnor_size_t i = 0; i < allocated; ++i)
    {
        if (ok)
        {
            ok = slots[i].status == CNOR_TASK_COMPLETE;
        }
        if (!cnor_qemu_stack_release(physical, &stacks[i]))
        {
            ok = CNOR_FALSE;
        }
    }
    return ok;
}
