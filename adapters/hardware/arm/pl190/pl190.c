/**
 * @file
 * @brief Native PL190 interrupt dispatch and acknowledgment.
 */
#include "adapters/hardware/arm/pl190/pl190.h"
#include "adapters/hardware/arm/pl190/register.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "adapters/hardware/mmio.h"

/**
 * @brief Controller attached to the native IRQ entry on this CPU.
 */
static cnor_pl190_t *current;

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

void
cnor_arm_irq_dispatch(void)
{
    if (current &&
        (cnor_mmio_read32(current->base + CNOR_PL190_IRQ_STATUS) & (1u << current->source)))
    {
        (void)cnor_mmio_read32(current->base + CNOR_PL190_VECTOR);
        (void)cnor_irq_dispatch(current->dispatcher, current->source);
    }
}
