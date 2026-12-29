/**
 * @file
 * @brief Bounded round-robin policy independent of task context switching.
 */
#include "cnor/scheduler.h"

bool
cnor_scheduler_init(cnor_scheduler_t *scheduler, cnor_task_slot_t *slots, size_t capacity)
{
    if (!scheduler || !slots || !capacity)
    {
        return false;
    }
    scheduler->slots = slots;
    scheduler->capacity = capacity;
    scheduler->count = 0;
    scheduler->next = 0;
    scheduler->busy = false;
    return true;
}

bool
cnor_scheduler_add(cnor_scheduler_t *scheduler, cnor_task_resume_fn_t resume, void *context)
{
    if (!scheduler || !resume || scheduler->busy || scheduler->count == scheduler->capacity)
    {
        return false;
    }
    for (size_t i = 0; i < scheduler->count; ++i)
    {
        if (scheduler->slots[i].resume == resume && scheduler->slots[i].context == context)
        {
            return false;
        }
    }
    cnor_task_slot_t *slot = &scheduler->slots[scheduler->count];
    slot->resume = resume;
    slot->context = context;
    slot->status = CNOR_TASK_READY;
    ++scheduler->count;
    return true;
}

cnor_scheduler_result_t
cnor_scheduler_step(cnor_scheduler_t *scheduler)
{
    if (!scheduler || scheduler->busy)
    {
        return CNOR_SCHEDULER_FAILURE;
    }
    size_t index = scheduler->next;
    for (size_t i = 0; i < scheduler->count; ++i)
    {
        cnor_task_slot_t *slot = &scheduler->slots[index];
        ++index;
        if (index == scheduler->count)
        {
            index = 0;
        }
        if (slot->status != CNOR_TASK_READY)
        {
            continue;
        }
        scheduler->next = index;
        scheduler->busy = true;
        slot->status = CNOR_TASK_RUNNING;
        cnor_task_result_t result = slot->resume(slot->context);
        scheduler->busy = false;
        switch (result)
        {
        case CNOR_TASK_YIELDED:
            slot->status = CNOR_TASK_READY;
            return CNOR_SCHEDULER_PROGRESS;
        case CNOR_TASK_FINISHED:
            slot->status = CNOR_TASK_COMPLETE;
            return CNOR_SCHEDULER_PROGRESS;
        default:
            slot->status = CNOR_TASK_FAILED;
            return CNOR_SCHEDULER_FAILURE;
        }
    }
    return CNOR_SCHEDULER_IDLE;
}
