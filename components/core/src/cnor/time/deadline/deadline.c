/**
 * @file
 * @brief Monotonic deadline storage and one-shot dispatch.
 */
#include "cnor/time/deadline.h"
#include "lh/math.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

lh_bool_t
cnor_deadline_init(cnor_deadline_queue_t *queue, cnor_deadline_slot_t *slots, lh_size_t capacity,
                   lh_uint64_t now)
{
    if (!queue || !slots || !capacity)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < capacity; ++i)
    {
        slots[i].handler = LH_NULL;
        slots[i].context = LH_NULL;
    }
    queue->slots = slots;
    queue->capacity = capacity;
    queue->now = now;
    queue->dispatching = LH_FALSE;
    return LH_TRUE;
}

lh_bool_t
cnor_deadline_schedule(cnor_deadline_queue_t *queue, lh_uint64_t delay,
                       cnor_deadline_handler_fn_t handler, void *context)
{
    lh_uint64_t due;
    if (!queue || !handler || !delay || queue->dispatching ||
        !lh_math_add_u64(queue->now, delay, &due))
    {
        return LH_FALSE;
    }
    cnor_deadline_slot_t *free_slot = LH_NULL;
    for (lh_size_t i = 0; i < queue->capacity; ++i)
    {
        cnor_deadline_slot_t *slot = &queue->slots[i];
        if (slot->handler == handler && slot->context == context)
        {
            return LH_FALSE;
        }
        if (!slot->handler && !free_slot)
        {
            free_slot = slot;
        }
    }
    if (!free_slot)
    {
        return LH_FALSE;
    }
    free_slot->due = due;
    free_slot->context = context;
    free_slot->handler = handler;
    return LH_TRUE;
}

lh_bool_t
cnor_deadline_cancel(cnor_deadline_queue_t *queue, cnor_deadline_handler_fn_t handler,
                     void *context)
{
    if (!queue || !handler || queue->dispatching)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < queue->capacity; ++i)
    {
        cnor_deadline_slot_t *slot = &queue->slots[i];
        if (slot->handler == handler && slot->context == context)
        {
            slot->handler = LH_NULL;
            slot->context = LH_NULL;
            return LH_TRUE;
        }
    }
    return LH_FALSE;
}

lh_bool_t
cnor_deadline_advance(cnor_deadline_queue_t *queue, lh_uint64_t elapsed)
{
    lh_uint64_t now;
    if (!queue || !elapsed || queue->dispatching || !lh_math_add_u64(queue->now, elapsed, &now))
    {
        return LH_FALSE;
    }
    queue->now = now;
    queue->dispatching = LH_TRUE;
    for (;;)
    {
        cnor_deadline_slot_t *earliest = LH_NULL;
        for (lh_size_t i = 0; i < queue->capacity; ++i)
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
        earliest->handler = LH_NULL;
        earliest->context = LH_NULL;
        handler(context, queue->now);
    }
    queue->dispatching = LH_FALSE;
    return LH_TRUE;
}
