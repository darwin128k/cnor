/**
 * @file
 * @brief Deliver modeled DB2010 interrupt cascades through CNOR IRQ.
 */
#include "adapters/hardware/db2010/irq/irq.h"
#include "adapters/hardware/db2010/irq/register.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "adapters/hardware/mmio.h"
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

/**
 * @brief Borrowed active single-CPU interrupt dispatcher.
 */
static cnor_irq_dispatcher_t *current;
/**
 * @brief Whether the optional keypad route is currently enabled.
 */
static lh_bool_t keypad_routed;
/**
 * @brief Optional completed supervisor timer IRQ hook.
 */
static cnor_irq_post_fn_t post_hook;
/**
 * @brief Borrowed hook state.
 */
static void *post_context;

lh_bool_t
cnor_db2010_irq_attach(cnor_irq_dispatcher_t *dispatcher)
{
    if (!dispatcher || current)
    {
        return LH_FALSE;
    }
    cnor_mmio_write32(CNOR_DB2010_IRQ_PRIMARY_MASK, LH_UINT32_MAX);
    cnor_mmio_write32(CNOR_DB2010_IRQ_SECONDARY_MASK, LH_UINT32_MAX);
    current = dispatcher;
    keypad_routed = LH_FALSE;
    cnor_mmio_write32(CNOR_DB2010_IRQ_SECONDARY_MASK, ~(1u << CNOR_DB2010_IRQ_TIMER_LINE));
    cnor_mmio_write32(CNOR_DB2010_IRQ_PRIMARY_MASK, ~(1u << CNOR_DB2010_IRQ_CASCADE));
    return LH_TRUE;
}

lh_bool_t
cnor_db2010_irq_keypad_route(cnor_irq_dispatcher_t *dispatcher, lh_bool_t enabled)
{
    if (!current || dispatcher != current || cnor_arm_irq_enabled() || enabled == keypad_routed)
    {
        return LH_FALSE;
    }
    lh_uint32_t timer_only = ~(1u << CNOR_DB2010_IRQ_CASCADE);
    if (enabled)
    {
        cnor_mmio_write32(CNOR_DB2010_IRQ_TERTIARY_MASK, ~(1u << CNOR_DB2010_IRQ_KEYPAD_LINE));
        cnor_mmio_write32(CNOR_DB2010_IRQ_PRIMARY_MASK,
                          timer_only & ~(1u << CNOR_DB2010_IRQ_TERTIARY_CASCADE));
    }
    else
    {
        cnor_mmio_write32(CNOR_DB2010_IRQ_PRIMARY_MASK, timer_only);
        cnor_mmio_write32(CNOR_DB2010_IRQ_TERTIARY_MASK, LH_UINT32_MAX);
    }
    keypad_routed = enabled;
    return LH_TRUE;
}

void
cnor_db2010_irq_detach(void)
{
    cnor_mmio_write32(CNOR_DB2010_IRQ_PRIMARY_MASK, LH_UINT32_MAX);
    cnor_mmio_write32(CNOR_DB2010_IRQ_SECONDARY_MASK, LH_UINT32_MAX);
    if (keypad_routed)
    {
        cnor_mmio_write32(CNOR_DB2010_IRQ_TERTIARY_MASK, LH_UINT32_MAX);
        keypad_routed = LH_FALSE;
    }
    current = LH_NULL;
    cnor_db2010_irq_post_detach();
}

void
cnor_db2010_irq_complete(void *context, lh_uint32_t source)
{
    (void)context;
    if (source == CNOR_DB2010_IRQ_TIMER)
    {
        cnor_mmio_write32(CNOR_DB2010_IRQ_SECONDARY_ACK, CNOR_DB2010_IRQ_ACK);
        cnor_mmio_write32(CNOR_DB2010_IRQ_PRIMARY_ACK, CNOR_DB2010_IRQ_ACK);
    }
    else if (source == CNOR_DB2010_IRQ_KEYPAD && keypad_routed)
    {
        cnor_mmio_write32(CNOR_DB2010_IRQ_TERTIARY_ACK, CNOR_DB2010_IRQ_ACK);
        cnor_mmio_write32(CNOR_DB2010_IRQ_PRIMARY_ACK, CNOR_DB2010_IRQ_ACK);
    }
}

lh_bool_t
cnor_db2010_irq_post_attach(cnor_irq_post_fn_t hook, void *context)
{
    if (!current || !hook || post_hook)
    {
        return LH_FALSE;
    }
    post_hook = hook;
    post_context = context;
    return LH_TRUE;
}

void
cnor_db2010_irq_post_detach(void)
{
    post_hook = LH_NULL;
    post_context = LH_NULL;
}

/**
 * @brief Select the primary IRQ once and read only its matching child bank.
 * @return The handled normalized source, or CNOR_DB2010_IRQ_SOURCES for none.
 */
static lh_uint32_t
dispatch(void)
{
    if (!current)
    {
        return CNOR_DB2010_IRQ_SOURCES;
    }
    lh_uint32_t primary = cnor_mmio_read32(CNOR_DB2010_IRQ_PRIMARY_SELECT);
    lh_uint32_t source = CNOR_DB2010_IRQ_SOURCES;
    if (primary == CNOR_DB2010_IRQ_CASCADE &&
        cnor_mmio_read32(CNOR_DB2010_IRQ_SECONDARY_SELECT) == CNOR_DB2010_IRQ_TIMER_LINE)
    {
        source = CNOR_DB2010_IRQ_TIMER;
    }
    else if (keypad_routed && primary == CNOR_DB2010_IRQ_TERTIARY_CASCADE &&
             cnor_mmio_read32(CNOR_DB2010_IRQ_TERTIARY_SELECT) == CNOR_DB2010_IRQ_KEYPAD_LINE)
    {
        source = CNOR_DB2010_IRQ_KEYPAD;
    }
    return source < CNOR_DB2010_IRQ_SOURCES && cnor_irq_dispatch(current, source)
               ? source
               : CNOR_DB2010_IRQ_SOURCES;
}

lh_bool_t
cnor_arm_irq_dispatch_user(void)
{
    /* Device IRQs are delivered, but only TIMER1 consumes a scheduling quantum. */
    return dispatch() == CNOR_DB2010_IRQ_TIMER;
}

lh_bool_t
cnor_arm_irq_dispatch(void)
{
    lh_uint32_t source = dispatch();
    if (source == CNOR_DB2010_IRQ_TIMER && post_hook)
    {
        post_hook(post_context);
    }
    return source < CNOR_DB2010_IRQ_SOURCES;
}
