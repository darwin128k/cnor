/**
 * @file
 * @brief Compose round-robin scheduling and native stacks on guest RAM pages.
 */
#include "targets/x86/multiboot/task.h"
#include "targets/x86/multiboot/layout.h"
#include "adapters/hardware/x86/task/task.h"
#include "cnor/scheduler.h"

/**
 * @brief Shared observation buffer for both task entries.
 */
struct cnor_qemu_task_trace
{
    /**
     * @brief Task identifiers in execution order.
     */
    size_t events[CNOR_QEMU_TASK_EVENTS];
    /**
     * @brief Number of recorded intervals.
     */
    size_t count;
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
    size_t identifier;
    /**
     * @brief Low physical address of this task's distinct stack.
     */
    uintptr_t base;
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
static bool
entry(void *context, const cnor_task_control_t *control)
{
    cnor_qemu_task_argument_t *argument = context;
    volatile size_t counter = argument->identifier;
    uintptr_t local_address = (uintptr_t)&counter;
    if (local_address < argument->base + sizeof(uint32_t) ||
        local_address >= argument->base + CNOR_QEMU_PAGE_SIZE)
    {
        return false;
    }
    for (size_t interval = 0; interval < CNOR_QEMU_TASK_INTERVALS; ++interval)
    {
        if (counter != argument->identifier + interval ||
            argument->trace->count == CNOR_QEMU_TASK_EVENTS)
        {
            return false;
        }
        argument->trace->events[argument->trace->count++] = argument->identifier;
        if (interval + 1u < CNOR_QEMU_TASK_INTERVALS)
        {
            ++counter;
            if (!control->yield(control->context))
            {
                return false;
            }
        }
    }
    return true;
}

bool
cnor_qemu_task_test(cnor_physical_t *physical)
{
    uint64_t frames[CNOR_QEMU_TASK_COUNT];
    cnor_x86_task_t tasks[CNOR_QEMU_TASK_COUNT];
    cnor_qemu_task_argument_t arguments[CNOR_QEMU_TASK_COUNT];
    cnor_task_slot_t slots[CNOR_QEMU_TASK_COUNT];
    cnor_qemu_task_trace_t trace;
    trace.count = 0;
    cnor_scheduler_t scheduler;
    bool ok = cnor_scheduler_init(&scheduler, slots, CNOR_QEMU_TASK_COUNT);
    size_t allocated = 0;
    while (ok && allocated < CNOR_QEMU_TASK_COUNT)
    {
        size_t i = allocated;
        if (!cnor_physical_allocate(physical, &frames[i]))
        {
            ok = false;
            break;
        }
        ++allocated;
        if (frames[i] > UINTPTR_MAX - CNOR_QEMU_PAGE_SIZE)
        {
            ok = false;
            break;
        }
        uintptr_t base = (uintptr_t)frames[i];
        *(volatile uint32_t *)base = CNOR_QEMU_TASK_GUARD;
        arguments[i].identifier = i;
        arguments[i].base = base;
        arguments[i].trace = &trace;
        ok = cnor_x86_task_init(&tasks[i], (void *)(base + sizeof(uint32_t)),
                                CNOR_QEMU_PAGE_SIZE - sizeof(uint32_t), entry, &arguments[i]) &&
             cnor_scheduler_add(&scheduler, cnor_x86_task_resume, &tasks[i]);
    }

    for (size_t i = 0; ok && i < CNOR_QEMU_TASK_EVENTS; ++i)
    {
        ok = cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS;
    }
    ok = ok && cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE &&
         trace.count == CNOR_QEMU_TASK_EVENTS;
    for (size_t i = 0; ok && i < CNOR_QEMU_TASK_EVENTS; ++i)
    {
        ok = trace.events[i] == i % CNOR_QEMU_TASK_COUNT;
    }
    for (size_t i = 0; i < allocated; ++i)
    {
        if (ok)
        {
            ok = slots[i].status == CNOR_TASK_COMPLETE &&
                 *(volatile uint32_t *)(uintptr_t)frames[i] == CNOR_QEMU_TASK_GUARD;
        }
        if (!cnor_physical_release(physical, frames[i]))
        {
            ok = false;
        }
    }
    return ok;
}
