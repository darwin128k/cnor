/**
 * @file
 * @brief Interrupt dispatch independent of controller and CPU.
 */
#include "cnor/irq.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Validate that a source is within initialized storage.
 * @param[in] dispatcher Borrowed dispatcher.
 * @param[in] source Source identifier.
 * @return true if the source is addressable, false otherwise.
 */
static lh_bool_t
source_valid(const cnor_irq_dispatcher_t *dispatcher, lh_u32_t source)
{
    return dispatcher && dispatcher->slots && dispatcher->complete && source < dispatcher->count;
}

lh_bool_t
cnor_irq_init(cnor_irq_dispatcher_t *dispatcher, cnor_irq_slot_t *slots, lh_usize_t count,
              cnor_irq_complete_fn_t complete, void *context)
{
    if (!dispatcher || !slots || !count || !complete)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        slots[i].handler = lh_null;
        slots[i].context = lh_null;
    }
    dispatcher->slots = slots;
    dispatcher->count = count;
    dispatcher->complete = complete;
    dispatcher->context = context;
    return lh_bool_true;
}

lh_bool_t
cnor_irq_bind(cnor_irq_dispatcher_t *dispatcher, lh_u32_t source, cnor_irq_handler_fn_t handler,
              void *context)
{
    if (!source_valid(dispatcher, source) || !handler || dispatcher->slots[source].handler)
    {
        return lh_bool_false;
    }
    dispatcher->slots[source].handler = handler;
    dispatcher->slots[source].context = context;
    return lh_bool_true;
}

lh_bool_t
cnor_irq_unbind(cnor_irq_dispatcher_t *dispatcher, lh_u32_t source)
{
    if (!source_valid(dispatcher, source) || !dispatcher->slots[source].handler)
    {
        return lh_bool_false;
    }
    dispatcher->slots[source].handler = lh_null;
    dispatcher->slots[source].context = lh_null;
    return lh_bool_true;
}

lh_bool_t
cnor_irq_unbind_exact(cnor_irq_dispatcher_t *dispatcher, lh_u32_t source,
                      cnor_irq_handler_fn_t handler, const void *context)
{
    if (!source_valid(dispatcher, source) || !handler ||
        dispatcher->slots[source].handler != handler ||
        dispatcher->slots[source].context != context)
    {
        return lh_bool_false;
    }
    return cnor_irq_unbind(dispatcher, source);
}

lh_bool_t
cnor_irq_dispatch(cnor_irq_dispatcher_t *dispatcher, lh_u32_t source)
{
    if (!source_valid(dispatcher, source))
    {
        return lh_bool_false;
    }
    cnor_irq_slot_t *slot = &dispatcher->slots[source];
    lh_bool_t handled = slot->handler != lh_null;
    if (handled)
    {
        slot->handler(slot->context, source);
    }
    dispatcher->complete(dispatcher->context, source);
    return handled;
}
