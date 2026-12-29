/**
 * @file
 * @brief Bounded round-robin policy independent of task context switching.
 */
#include "cnor/scheduler.h"
#include "cnor/event.h"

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
    scheduler->current = 0;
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
    slot->event = NULL;
    ++scheduler->count;
    return true;
}

bool
cnor_scheduler_cancel(cnor_scheduler_t *scheduler, cnor_task_resume_fn_t resume, void *context)
{
    if (!scheduler || !resume || scheduler->busy)
    {
        return false;
    }
    for (size_t i = 0; i < scheduler->count; ++i)
    {
        cnor_task_slot_t *slot = &scheduler->slots[i];
        if (slot->resume == resume && slot->context == context)
        {
            if (slot->status != CNOR_TASK_READY && slot->status != CNOR_TASK_WAITING &&
                slot->status != CNOR_TASK_CANCELLED)
            {
                return false;
            }
            slot->event = NULL;
            slot->status = CNOR_TASK_CANCELLED;
            return true;
        }
    }
    return false;
}

bool
cnor_scheduler_remove(cnor_scheduler_t *scheduler, cnor_task_resume_fn_t resume, void *context)
{
    if (!scheduler || !resume || scheduler->busy)
    {
        return false;
    }
    for (size_t i = 0; i < scheduler->count; ++i)
    {
        cnor_task_slot_t *slot = &scheduler->slots[i];
        if (slot->resume != resume || slot->context != context)
        {
            continue;
        }
        if (slot->status != CNOR_TASK_COMPLETE && slot->status != CNOR_TASK_FAILED &&
            slot->status != CNOR_TASK_CANCELLED)
        {
            return false;
        }
        for (size_t j = i + 1u; j < scheduler->count; ++j)
        {
            scheduler->slots[j - 1u] = scheduler->slots[j];
        }
        --scheduler->count;
        cnor_task_slot_t *last = &scheduler->slots[scheduler->count];
        last->resume = NULL;
        last->context = NULL;
        last->event = NULL;
        last->status = CNOR_TASK_CANCELLED;
        if (i < scheduler->next)
        {
            --scheduler->next;
        }
        if (scheduler->next == scheduler->count)
        {
            scheduler->next = 0;
        }
        scheduler->current = 0;
        return true;
    }
    return false;
}

bool
cnor_scheduler_has_waiter(const cnor_scheduler_t *scheduler, const cnor_event_t *event)
{
    if (!scheduler || !event)
    {
        return false;
    }
    for (size_t i = 0; i < scheduler->count; ++i)
    {
        const cnor_task_slot_t *slot = &scheduler->slots[i];
        if (slot->status == CNOR_TASK_WAITING && slot->event == event)
        {
            return true;
        }
    }
    return false;
}

cnor_scheduler_wait_result_t
cnor_scheduler_wait(cnor_scheduler_t *scheduler, cnor_event_t *event)
{
    if (!scheduler || !event || !scheduler->busy)
    {
        return CNOR_WAIT_ERROR;
    }
    cnor_task_slot_t *slot = &scheduler->slots[scheduler->current];
    if (slot->status != CNOR_TASK_RUNNING)
    {
        return CNOR_WAIT_ERROR;
    }
    if (cnor_event_take(event))
    {
        return CNOR_WAIT_READY;
    }
    slot->event = event;
    slot->status = CNOR_TASK_WAITING;
    return CNOR_WAIT_BLOCKED;
}

bool
cnor_scheduler_signal(cnor_scheduler_t *scheduler, cnor_event_t *event)
{
    if (!scheduler || !event)
    {
        return false;
    }
    for (size_t i = 0; i < scheduler->count; ++i)
    {
        cnor_task_slot_t *slot = &scheduler->slots[i];
        if (slot->status == CNOR_TASK_WAITING && slot->event == event)
        {
            slot->event = NULL;
            slot->status = CNOR_TASK_READY;
            return true;
        }
    }
    return cnor_event_post(event);
}

cnor_scheduler_result_t
cnor_scheduler_step(cnor_scheduler_t *scheduler)
{
    if (!scheduler || scheduler->busy)
    {
        return CNOR_SCHEDULER_FAILURE;
    }
    size_t index = scheduler->next;
    bool waiting = false;
    for (size_t i = 0; i < scheduler->count; ++i)
    {
        cnor_task_slot_t *slot = &scheduler->slots[index];
        scheduler->current = index;
        ++index;
        if (index == scheduler->count)
        {
            index = 0;
        }
        if (slot->status != CNOR_TASK_READY)
        {
            waiting = waiting || slot->status == CNOR_TASK_WAITING;
            continue;
        }
        scheduler->next = index;
        scheduler->busy = true;
        slot->status = CNOR_TASK_RUNNING;
        cnor_task_result_t result = slot->resume(slot->context);
        scheduler->busy = false;
        if (result == CNOR_TASK_BLOCKED &&
            (slot->status == CNOR_TASK_WAITING || slot->status == CNOR_TASK_READY))
        {
            return CNOR_SCHEDULER_PROGRESS;
        }
        if (slot->status == CNOR_TASK_RUNNING)
        {
            if (result == CNOR_TASK_YIELDED)
            {
                slot->status = CNOR_TASK_READY;
                return CNOR_SCHEDULER_PROGRESS;
            }
            if (result == CNOR_TASK_FINISHED)
            {
                slot->status = CNOR_TASK_COMPLETE;
                return CNOR_SCHEDULER_PROGRESS;
            }
        }
        slot->event = NULL;
        slot->status = CNOR_TASK_FAILED;
        return CNOR_SCHEDULER_FAILURE;
    }
    return waiting ? CNOR_SCHEDULER_WAITING : CNOR_SCHEDULER_IDLE;
}
