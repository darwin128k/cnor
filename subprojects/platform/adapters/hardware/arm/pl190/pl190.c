/**
 * @file
 * @brief Native PL190 interrupt dispatch and acknowledgment.
 */
#include "adapters/hardware/arm/pl190/pl190.h"
#include "adapters/hardware/arm/pl190/register.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "adapters/hardware/mmio.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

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

cnor_bool_t
cnor_pl190_attach(cnor_pl190_t *controller)
{
    if (!controller || !controller->dispatcher || controller->source >= CNOR_PL190_SOURCES ||
        current)
    {
        return CNOR_FALSE;
    }
    cnor_mmio_write32(controller->base + CNOR_PL190_CLEAR, CNOR_UINT32_MAX);
    cnor_mmio_write32(controller->base + CNOR_PL190_SELECT, 0);
    current = controller;
    cnor_mmio_write32(controller->base + CNOR_PL190_ENABLE, 1u << controller->source);
    return CNOR_TRUE;
}

void
cnor_pl190_detach(cnor_pl190_t *controller)
{
    cnor_mmio_write32(controller->base + CNOR_PL190_CLEAR, CNOR_UINT32_MAX);
    current = CNOR_NULL;
    cnor_pl190_post_detach();
}

cnor_bool_t
cnor_pl190_pending(const cnor_pl190_t *controller)
{
    return controller && controller->source < CNOR_PL190_SOURCES &&
           (cnor_mmio_read32(controller->base + CNOR_PL190_IRQ_STATUS) &
            (1u << controller->source)) != 0;
}

void
cnor_pl190_complete(void *context, cnor_uint32_t source)
{
    cnor_pl190_t *controller = context;
    if (source == controller->source)
    {
        cnor_mmio_write32(controller->base + CNOR_PL190_VECTOR, 0);
    }
}

cnor_bool_t
cnor_pl190_post_attach(cnor_irq_post_fn_t hook, void *context)
{
    if (!current || !hook || post_hook)
    {
        return CNOR_FALSE;
    }
    post_hook = hook;
    post_context = context;
    return CNOR_TRUE;
}

void
cnor_pl190_post_detach(void)
{
    post_hook = CNOR_NULL;
    post_context = CNOR_NULL;
}

cnor_bool_t
cnor_arm_irq_dispatch_user(void)
{
    if (!cnor_pl190_pending(current))
    {
        return CNOR_FALSE;
    }
    (void)cnor_mmio_read32(current->base + CNOR_PL190_VECTOR);
    return cnor_irq_dispatch(current->dispatcher, current->source);
}

cnor_bool_t
cnor_arm_irq_dispatch(void)
{
    cnor_bool_t delivered = cnor_arm_irq_dispatch_user();
    if (delivered && post_hook)
    {
        post_hook(post_context);
    }
    return delivered;
}
