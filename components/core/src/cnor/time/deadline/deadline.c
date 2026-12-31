/**
 * @file
 * @brief Monotonic deadline storage and one-shot dispatch.
 */
#include "cnor/time/deadline.h"
#include "cnor/math.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_bool_t
cnor_deadline_init(cnor_deadline_queue_t *queue, cnor_deadline_slot_t *slots, cnor_size_t capacity,
                   cnor_uint64_t now)
{
    if (!queue || !slots || !capacity)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < capacity; ++i)
    {
        slots[i].handler = CNOR_NULL;
        slots[i].context = CNOR_NULL;
    }
    queue->slots = slots;
    queue->capacity = capacity;
    queue->now = now;
    queue->dispatching = CNOR_FALSE;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_deadline_schedule(cnor_deadline_queue_t *queue, cnor_uint64_t delay,
                       cnor_deadline_handler_fn_t handler, void *context)
{
    cnor_uint64_t due;
    if (!queue || !handler || !delay || queue->dispatching ||
        !cnor_math_add_u64(queue->now, delay, &due))
    {
        return CNOR_FALSE;
    }
    cnor_deadline_slot_t *free_slot = CNOR_NULL;
    for (cnor_size_t i = 0; i < queue->capacity; ++i)
    {
        cnor_deadline_slot_t *slot = &queue->slots[i];
        if (slot->handler == handler && slot->context == context)
        {
            return CNOR_FALSE;
        }
        if (!slot->handler && !free_slot)
        {
            free_slot = slot;
        }
    }
    if (!free_slot)
    {
        return CNOR_FALSE;
    }
    free_slot->due = due;
    free_slot->context = context;
    free_slot->handler = handler;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_deadline_cancel(cnor_deadline_queue_t *queue, cnor_deadline_handler_fn_t handler,
                     void *context)
{
    if (!queue || !handler || queue->dispatching)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < queue->capacity; ++i)
    {
        cnor_deadline_slot_t *slot = &queue->slots[i];
        if (slot->handler == handler && slot->context == context)
        {
            slot->handler = CNOR_NULL;
            slot->context = CNOR_NULL;
            return CNOR_TRUE;
        }
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_deadline_advance(cnor_deadline_queue_t *queue, cnor_uint64_t elapsed)
{
    cnor_uint64_t now;
    if (!queue || !elapsed || queue->dispatching || !cnor_math_add_u64(queue->now, elapsed, &now))
    {
        return CNOR_FALSE;
    }
    queue->now = now;
    queue->dispatching = CNOR_TRUE;
    for (;;)
    {
        cnor_deadline_slot_t *earliest = CNOR_NULL;
        for (cnor_size_t i = 0; i < queue->capacity; ++i)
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
        earliest->handler = CNOR_NULL;
        earliest->context = CNOR_NULL;
        handler(context, queue->now);
    }
    queue->dispatching = CNOR_FALSE;
    return CNOR_TRUE;
}
