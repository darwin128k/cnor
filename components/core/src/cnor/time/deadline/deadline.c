/**
 * @file
 * @brief Monotonic deadline storage and one-shot dispatch.
 */
#include "cnor/time/deadline.h"
#include "lh/core/util/interval.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_bool_t
cnor_deadline_init(cnor_deadline_queue_t *queue, cnor_deadline_slot_t *slots, lh_usize_t capacity,
                   lh_u64_t now)
{
    if (!queue || !slots || !capacity)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < capacity; ++i)
    {
        slots[i].handler = lh_null;
        slots[i].context = lh_null;
    }
    queue->slots = slots;
    queue->capacity = capacity;
    queue->now = now;
    queue->dispatching = lh_bool_false;
    return lh_bool_true;
}

lh_bool_t
cnor_deadline_schedule(cnor_deadline_queue_t *queue, lh_u64_t delay,
                       cnor_deadline_handler_fn_t handler, void *context)
{
    if (!queue || !handler || !delay || queue->dispatching ||
        lh_interval_closed_is_add_overflow(queue->now, delay, 0u, LH_U64_T_MAX))
    {
        return lh_bool_false;
    }
    lh_u64_t due = queue->now + delay;
    cnor_deadline_slot_t *free_slot = lh_null;
    for (lh_usize_t i = 0; i < queue->capacity; ++i)
    {
        cnor_deadline_slot_t *slot = &queue->slots[i];
        if (slot->handler == handler && slot->context == context)
        {
            return lh_bool_false;
        }
        if (!slot->handler && !free_slot)
        {
            free_slot = slot;
        }
    }
    if (!free_slot)
    {
        return lh_bool_false;
    }
    free_slot->due = due;
    free_slot->context = context;
    free_slot->handler = handler;
    return lh_bool_true;
}

lh_bool_t
cnor_deadline_cancel(cnor_deadline_queue_t *queue, cnor_deadline_handler_fn_t handler,
                     void *context)
{
    if (!queue || !handler || queue->dispatching)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < queue->capacity; ++i)
    {
        cnor_deadline_slot_t *slot = &queue->slots[i];
        if (slot->handler == handler && slot->context == context)
        {
            slot->handler = lh_null;
            slot->context = lh_null;
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

lh_bool_t
cnor_deadline_advance(cnor_deadline_queue_t *queue, lh_u64_t elapsed)
{
    if (!queue || !elapsed || queue->dispatching ||
        lh_interval_closed_is_add_overflow(queue->now, elapsed, 0u, LH_U64_T_MAX))
    {
        return lh_bool_false;
    }
    queue->now += elapsed;
    queue->dispatching = lh_bool_true;
    for (;;)
    {
        cnor_deadline_slot_t *earliest = lh_null;
        for (lh_usize_t i = 0; i < queue->capacity; ++i)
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
        earliest->handler = lh_null;
        earliest->context = lh_null;
        handler(context, queue->now);
    }
    queue->dispatching = lh_bool_false;
    return lh_bool_true;
}
