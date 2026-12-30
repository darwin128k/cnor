/**
 * @file
 * @brief Interrupt dispatch independent of controller and CPU.
 */
#include "cnor/irq.h"

/**
 * @brief Validate that a source is within initialized storage.
 * @param[in] dispatcher Borrowed dispatcher.
 * @param[in] source Source identifier.
 * @return true if the source is addressable, false otherwise.
 */
static bool
source_valid(const cnor_irq_dispatcher_t *dispatcher, uint32_t source)
{
    return dispatcher && dispatcher->slots && dispatcher->complete && source < dispatcher->count;
}

bool
cnor_irq_init(cnor_irq_dispatcher_t *dispatcher, cnor_irq_slot_t *slots, size_t count,
              cnor_irq_complete_fn_t complete, void *context)
{
    if (!dispatcher || !slots || !count || !complete)
    {
        return false;
    }
    for (size_t i = 0; i < count; ++i)
    {
        slots[i].handler = NULL;
        slots[i].context = NULL;
    }
    dispatcher->slots = slots;
    dispatcher->count = count;
    dispatcher->complete = complete;
    dispatcher->context = context;
    return true;
}

bool
cnor_irq_bind(cnor_irq_dispatcher_t *dispatcher, uint32_t source, cnor_irq_handler_fn_t handler,
              void *context)
{
    if (!source_valid(dispatcher, source) || !handler || dispatcher->slots[source].handler)
    {
        return false;
    }
    dispatcher->slots[source].handler = handler;
    dispatcher->slots[source].context = context;
    return true;
}

bool
cnor_irq_unbind(cnor_irq_dispatcher_t *dispatcher, uint32_t source)
{
    if (!source_valid(dispatcher, source) || !dispatcher->slots[source].handler)
    {
        return false;
    }
    dispatcher->slots[source].handler = NULL;
    dispatcher->slots[source].context = NULL;
    return true;
}

bool
cnor_irq_dispatch(cnor_irq_dispatcher_t *dispatcher, uint32_t source)
{
    if (!source_valid(dispatcher, source))
    {
        return false;
    }
    cnor_irq_slot_t *slot = &dispatcher->slots[source];
    bool handled = slot->handler != NULL;
    if (handled)
    {
        slot->handler(slot->context, source);
    }
    dispatcher->complete(dispatcher->context, source);
    return handled;
}
