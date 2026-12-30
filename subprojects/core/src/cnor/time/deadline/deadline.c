/**
 * @file
 * @brief Monotonic deadline storage and one-shot dispatch.
 */
#include "cnor/time/deadline.h"
#include "cnor/math.h"

bool
cnor_deadline_init(cnor_deadline_queue_t *queue, cnor_deadline_slot_t *slots, size_t capacity,
                   uint64_t now)
{
    if (!queue || !slots || !capacity)
    {
        return false;
    }
    for (size_t i = 0; i < capacity; ++i)
    {
        slots[i].handler = NULL;
        slots[i].context = NULL;
    }
    queue->slots = slots;
    queue->capacity = capacity;
    queue->now = now;
    queue->dispatching = false;
    return true;
}

bool
cnor_deadline_schedule(cnor_deadline_queue_t *queue, uint64_t delay,
                       cnor_deadline_handler_fn_t handler, void *context)
{
    uint64_t due;
    if (!queue || !handler || !delay || queue->dispatching ||
        !cnor_math_add_u64(queue->now, delay, &due))
    {
        return false;
    }
    cnor_deadline_slot_t *free_slot = NULL;
    for (size_t i = 0; i < queue->capacity; ++i)
    {
        cnor_deadline_slot_t *slot = &queue->slots[i];
        if (slot->handler == handler && slot->context == context)
        {
            return false;
        }
        if (!slot->handler && !free_slot)
        {
            free_slot = slot;
        }
    }
    if (!free_slot)
    {
        return false;
    }
    free_slot->due = due;
    free_slot->context = context;
    free_slot->handler = handler;
    return true;
}

bool
cnor_deadline_cancel(cnor_deadline_queue_t *queue, cnor_deadline_handler_fn_t handler,
                     void *context)
{
    if (!queue || !handler || queue->dispatching)
    {
        return false;
    }
    for (size_t i = 0; i < queue->capacity; ++i)
    {
        cnor_deadline_slot_t *slot = &queue->slots[i];
        if (slot->handler == handler && slot->context == context)
        {
            slot->handler = NULL;
            slot->context = NULL;
            return true;
        }
    }
    return false;
}

bool
cnor_deadline_advance(cnor_deadline_queue_t *queue, uint64_t elapsed)
{
    uint64_t now;
    if (!queue || !elapsed || queue->dispatching || !cnor_math_add_u64(queue->now, elapsed, &now))
    {
        return false;
    }
    queue->now = now;
    queue->dispatching = true;
    for (;;)
    {
        cnor_deadline_slot_t *earliest = NULL;
        for (size_t i = 0; i < queue->capacity; ++i)
        {
            cnor_deadline_slot_t *slot = &queue->slots[i];
            if (slot->handler && slot->due <= queue->now &&
                (!earliest || slot->due < earliest->due))
            {
                earliest = slot;
            }
        }
        if (!earliest)
        {
            break;
        }
        cnor_deadline_handler_fn_t handler = earliest->handler;
        void *context = earliest->context;
        earliest->handler = NULL;
        earliest->context = NULL;
        handler(context, queue->now);
    }
    queue->dispatching = false;
    return true;
}
