/**
 * @file
 * @brief Interrupt dispatch independent of controller and CPU.
 */
#include "cnor/irq.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Validate that a source is within initialized storage.
 * @param[in] dispatcher Borrowed dispatcher.
 * @param[in] source Source identifier.
 * @return true if the source is addressable, false otherwise.
 */
static cnor_bool_t
source_valid(const cnor_irq_dispatcher_t *dispatcher, cnor_uint32_t source)
{
    return dispatcher && dispatcher->slots && dispatcher->complete && source < dispatcher->count;
}

cnor_bool_t
cnor_irq_init(cnor_irq_dispatcher_t *dispatcher, cnor_irq_slot_t *slots, cnor_size_t count,
              cnor_irq_complete_fn_t complete, void *context)
{
    if (!dispatcher || !slots || !count || !complete)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        slots[i].handler = CNOR_NULL;
        slots[i].context = CNOR_NULL;
    }
    dispatcher->slots = slots;
    dispatcher->count = count;
    dispatcher->complete = complete;
    dispatcher->context = context;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_irq_bind(cnor_irq_dispatcher_t *dispatcher, cnor_uint32_t source,
              cnor_irq_handler_fn_t handler, void *context)
{
    if (!source_valid(dispatcher, source) || !handler || dispatcher->slots[source].handler)
    {
        return CNOR_FALSE;
    }
    dispatcher->slots[source].handler = handler;
    dispatcher->slots[source].context = context;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_irq_unbind(cnor_irq_dispatcher_t *dispatcher, cnor_uint32_t source)
{
    if (!source_valid(dispatcher, source) || !dispatcher->slots[source].handler)
    {
        return CNOR_FALSE;
    }
    dispatcher->slots[source].handler = CNOR_NULL;
    dispatcher->slots[source].context = CNOR_NULL;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_irq_dispatch(cnor_irq_dispatcher_t *dispatcher, cnor_uint32_t source)
{
    if (!source_valid(dispatcher, source))
    {
        return CNOR_FALSE;
    }
    cnor_irq_slot_t *slot = &dispatcher->slots[source];
    cnor_bool_t handled = slot->handler != CNOR_NULL;
    if (handled)
    {
        slot->handler(slot->context, source);
    }
    dispatcher->complete(dispatcher->context, source);
    return handled;
}
