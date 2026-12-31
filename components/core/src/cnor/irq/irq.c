/**
 * @file
 * @brief Interrupt dispatch independent of controller and CPU.
 */
#include "cnor/irq.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

/**
 * @brief Validate that a source is within initialized storage.
 * @param[in] dispatcher Borrowed dispatcher.
 * @param[in] source Source identifier.
 * @return true if the source is addressable, false otherwise.
 */
static lh_bool_t
source_valid(const cnor_irq_dispatcher_t *dispatcher, lh_uint32_t source)
{
    return dispatcher && dispatcher->slots && dispatcher->complete && source < dispatcher->count;
}

lh_bool_t
cnor_irq_init(cnor_irq_dispatcher_t *dispatcher, cnor_irq_slot_t *slots, lh_size_t count,
              cnor_irq_complete_fn_t complete, void *context)
{
    if (!dispatcher || !slots || !count || !complete)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < count; ++i)
    {
        slots[i].handler = LH_NULL;
        slots[i].context = LH_NULL;
    }
    dispatcher->slots = slots;
    dispatcher->count = count;
    dispatcher->complete = complete;
    dispatcher->context = context;
    return LH_TRUE;
}

lh_bool_t
cnor_irq_bind(cnor_irq_dispatcher_t *dispatcher, lh_uint32_t source, cnor_irq_handler_fn_t handler,
              void *context)
{
    if (!source_valid(dispatcher, source) || !handler || dispatcher->slots[source].handler)
    {
        return LH_FALSE;
    }
    dispatcher->slots[source].handler = handler;
    dispatcher->slots[source].context = context;
    return LH_TRUE;
}

lh_bool_t
cnor_irq_unbind(cnor_irq_dispatcher_t *dispatcher, lh_uint32_t source)
{
    if (!source_valid(dispatcher, source) || !dispatcher->slots[source].handler)
    {
        return LH_FALSE;
    }
    dispatcher->slots[source].handler = LH_NULL;
    dispatcher->slots[source].context = LH_NULL;
    return LH_TRUE;
}

lh_bool_t
cnor_irq_dispatch(cnor_irq_dispatcher_t *dispatcher, lh_uint32_t source)
{
    if (!source_valid(dispatcher, source))
    {
        return LH_FALSE;
    }
    cnor_irq_slot_t *slot = &dispatcher->slots[source];
    lh_bool_t handled = slot->handler != LH_NULL;
    if (handled)
    {
        slot->handler(slot->context, source);
    }
    dispatcher->complete(dispatcher->context, source);
    return handled;
}
