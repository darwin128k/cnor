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
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Controller attached to the native IRQ entry on this CPU.
 */
static cnor_pl190_t *current;

/**
 * @brief Optional callback after controller completion.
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
    cnor_mmio_write32(controller->base + CNOR_PL190_ENABLE, 1u << controller->source);
    return lh_bool_true;
}

void
cnor_pl190_detach(cnor_pl190_t *controller)
{
    cnor_mmio_write32(controller->base + CNOR_PL190_CLEAR, LH_U32_T_MAX);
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
    if (source == controller->source)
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

lh_bool_t
cnor_arm_irq_dispatch_user(void)
{
    if (!cnor_pl190_pending(current))
    {
        return lh_bool_false;
    }
    (void)cnor_mmio_read32(current->base + CNOR_PL190_VECTOR);
    return cnor_irq_dispatch(current->dispatcher, current->source);
}

lh_bool_t
cnor_arm_irq_dispatch(void)
{
    lh_bool_t delivered = cnor_arm_irq_dispatch_user();
    if (delivered && post_hook)
    {
        post_hook(post_context);
    }
    return delivered;
}
