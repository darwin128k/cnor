/**
 * @file
 * @brief Native PL190 interrupt dispatch and acknowledgment.
 */
#include "adapters/hardware/arm/pl190/pl190.h"
#include "adapters/hardware/arm/pl190/register.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "adapters/hardware/mmio.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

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

bool
cnor_pl190_attach(cnor_pl190_t *controller)
{
    if (!controller || !controller->dispatcher || controller->source >= CNOR_PL190_SOURCES ||
        current)
    {
        return false;
    }
    cnor_mmio_write32(controller->base + CNOR_PL190_CLEAR, UINT32_MAX);
    cnor_mmio_write32(controller->base + CNOR_PL190_SELECT, 0);
    current = controller;
    cnor_mmio_write32(controller->base + CNOR_PL190_ENABLE, 1u << controller->source);
    return true;
}

void
cnor_pl190_detach(cnor_pl190_t *controller)
{
    cnor_mmio_write32(controller->base + CNOR_PL190_CLEAR, UINT32_MAX);
    current = NULL;
    cnor_pl190_post_detach();
}

bool
cnor_pl190_pending(const cnor_pl190_t *controller)
{
    return controller && controller->source < CNOR_PL190_SOURCES &&
           (cnor_mmio_read32(controller->base + CNOR_PL190_IRQ_STATUS) &
            (1u << controller->source)) != 0;
}

void
cnor_pl190_complete(void *context, uint32_t source)
{
    cnor_pl190_t *controller = context;
    if (source == controller->source)
    {
        cnor_mmio_write32(controller->base + CNOR_PL190_VECTOR, 0);
    }
}

bool
cnor_pl190_post_attach(cnor_irq_post_fn_t hook, void *context)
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
cnor_pl190_post_detach(void)
{
    post_hook = NULL;
    post_context = NULL;
}

bool
cnor_arm_irq_dispatch_user(void)
{
    if (!cnor_pl190_pending(current))
    {
        return false;
    }
    (void)cnor_mmio_read32(current->base + CNOR_PL190_VECTOR);
    return cnor_irq_dispatch(current->dispatcher, current->source);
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
