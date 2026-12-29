/**
 * @file
 * @brief Deliver only the modeled DB2010 TIMER1 cascade through CNOR IRQ.
 */
#include "adapters/hardware/db2010/irq/irq.h"
#include "adapters/hardware/db2010/irq/register.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "adapters/hardware/mmio.h"

/**
 * @brief Borrowed active single-CPU interrupt dispatcher.
 */
static cnor_irq_dispatcher_t *current;
/**
 * @brief Optional completed supervisor IRQ hook.
 */
static cnor_irq_post_fn_t post_hook;
/**
 * @brief Borrowed hook state.
 */
static void *post_context;

bool
cnor_db2010_irq_attach(cnor_irq_dispatcher_t *dispatcher)
{
    if (!dispatcher || current)
    {
        return false;
    }
    cnor_mmio_write32(CNOR_DB2010_IRQ_PRIMARY_MASK, UINT32_MAX);
    cnor_mmio_write32(CNOR_DB2010_IRQ_SECONDARY_MASK, UINT32_MAX);
    current = dispatcher;
    cnor_mmio_write32(CNOR_DB2010_IRQ_SECONDARY_MASK, ~(1u << CNOR_DB2010_IRQ_TIMER_LINE));
    cnor_mmio_write32(CNOR_DB2010_IRQ_PRIMARY_MASK, ~(1u << CNOR_DB2010_IRQ_CASCADE));
    return true;
}

void
cnor_db2010_irq_detach(void)
{
    cnor_mmio_write32(CNOR_DB2010_IRQ_PRIMARY_MASK, UINT32_MAX);
    cnor_mmio_write32(CNOR_DB2010_IRQ_SECONDARY_MASK, UINT32_MAX);
    current = NULL;
    cnor_db2010_irq_post_detach();
}

void
cnor_db2010_irq_complete(void *context, uint32_t source)
{
    (void)context;
    if (source == CNOR_DB2010_IRQ_TIMER)
    {
        cnor_mmio_write32(CNOR_DB2010_IRQ_SECONDARY_ACK, CNOR_DB2010_IRQ_ACK);
        cnor_mmio_write32(CNOR_DB2010_IRQ_PRIMARY_ACK, CNOR_DB2010_IRQ_ACK);
    }
}

bool
cnor_db2010_irq_post_attach(cnor_irq_post_fn_t hook, void *context)
{
    if (!current || !hook || post_hook)
    {
        return false;
    }
    post_hook = hook;
    post_context = context;
    return true;
}

void
cnor_db2010_irq_post_detach(void)
{
    post_hook = NULL;
    post_context = NULL;
}

bool
cnor_arm_irq_dispatch_user(void)
{
    return current && cnor_mmio_read32(CNOR_DB2010_IRQ_PRIMARY_SELECT) == CNOR_DB2010_IRQ_CASCADE &&
           cnor_mmio_read32(CNOR_DB2010_IRQ_SECONDARY_SELECT) == CNOR_DB2010_IRQ_TIMER_LINE &&
           cnor_irq_dispatch(current, CNOR_DB2010_IRQ_TIMER);
}

bool
cnor_arm_irq_dispatch(void)
{
    bool delivered = cnor_arm_irq_dispatch_user();
    if (delivered && post_hook)
    {
        post_hook(post_context);
    }
    return delivered;
}
