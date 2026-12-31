/**
 * @file
 * @brief Native PL190 interrupt dispatch and acknowledgment.
 */
#include "adapters/hardware/arm/pl190/pl190.h"
#include "adapters/hardware/arm/pl190/register.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "adapters/hardware/mmio.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/bit/scan.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Controller attached to the native IRQ entry on this CPU.
 */
static cnor_pl190_t *current;

/**
 * @brief Optional callback after timer completion.
 */
static cnor_irq_post_fn_t post_hook;

/**
 * @brief Borrowed post-delivery callback state.
 */
static void *post_context;

lh_bool_t
cnor_pl190_attach(cnor_pl190_t *controller)
{
    if (!controller || !controller->dispatcher || controller->source >= CNOR_PL190_SOURCES ||
        current)
    {
        return lh_bool_false;
    }
    cnor_mmio_write32(controller->base + CNOR_PL190_CLEAR, LH_U32_T_MAX);
    cnor_mmio_write32(controller->base + CNOR_PL190_SELECT, 0);
    current = controller;
    controller->routed = 1u << controller->source;
    cnor_mmio_write32(controller->base + CNOR_PL190_ENABLE, controller->routed);
    return lh_bool_true;
}

lh_bool_t
cnor_pl190_route(cnor_pl190_t *controller, lh_u32_t source, lh_bool_t enabled)
{
    if (!controller || controller != current || source >= CNOR_PL190_SOURCES ||
        source == controller->source)
    {
        return lh_bool_false;
    }
    lh_u32_t bit = 1u << source;
    if (enabled)
    {
        controller->routed |= bit;
        cnor_mmio_write32(controller->base + CNOR_PL190_ENABLE, bit);
    }
    else
    {
        cnor_mmio_write32(controller->base + CNOR_PL190_CLEAR, bit);
        controller->routed &= ~bit;
    }
    return lh_bool_true;
}

void
cnor_pl190_detach(cnor_pl190_t *controller)
{
    cnor_mmio_write32(controller->base + CNOR_PL190_CLEAR, LH_U32_T_MAX);
    controller->routed = 0;
    current = lh_null;
    cnor_pl190_post_detach();
}

lh_bool_t
cnor_pl190_pending(const cnor_pl190_t *controller)
{
    return controller && controller->source < CNOR_PL190_SOURCES &&
           (cnor_mmio_read32(controller->base + CNOR_PL190_IRQ_STATUS) &
            (1u << controller->source)) != 0;
}

void
cnor_pl190_complete(void *context, lh_u32_t source)
{
    cnor_pl190_t *controller = context;
    if (source < CNOR_PL190_SOURCES && (controller->routed & (1u << source)))
    {
        cnor_mmio_write32(controller->base + CNOR_PL190_VECTOR, 0);
    }
}

lh_bool_t
cnor_pl190_post_attach(cnor_irq_post_fn_t hook, void *context)
{
    if (!current || !hook || post_hook)
    {
        return lh_bool_false;
    }
    post_hook = hook;
    post_context = context;
    return lh_bool_true;
}

void
cnor_pl190_post_detach(void)
{
    post_hook = lh_null;
    post_context = lh_null;
}

/**
 * @brief Deliver one pending source, the timer before the devices.
 * @return The handled source, or CNOR_PL190_SOURCES for none.
 */
static lh_u32_t
dispatch(void)
{
    if (!current)
    {
        return CNOR_PL190_SOURCES;
    }
    lh_u32_t pending = cnor_mmio_read32(current->base + CNOR_PL190_IRQ_STATUS) & current->routed;
    if (!pending)
    {
        return CNOR_PL190_SOURCES;
    }
    lh_u32_t source = pending & (1u << current->source)
                          ? current->source
                          : (lh_u32_t)lh_bit_scan_forward_u32(pending);
    (void)cnor_mmio_read32(current->base + CNOR_PL190_VECTOR);
    return cnor_irq_dispatch(current->dispatcher, source) ? source : CNOR_PL190_SOURCES;
}

lh_bool_t
cnor_arm_irq_dispatch_user(void)
{
    /* Device IRQs are delivered, but only the timer consumes a scheduling quantum. */
    lh_u32_t source = dispatch();
    return source < CNOR_PL190_SOURCES && source == current->source;
}

lh_bool_t
cnor_arm_irq_dispatch(void)
{
    lh_u32_t source = dispatch();
    lh_bool_t delivered = source < CNOR_PL190_SOURCES;
    if (delivered && source == current->source && post_hook)
    {
        post_hook(post_context);
    }
    return delivered;
}
