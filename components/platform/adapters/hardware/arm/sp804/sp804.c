/**
 * @file
 * @brief Native SP804 periodic interrupt operations.
 */
#include "adapters/hardware/arm/sp804/sp804.h"
#include "adapters/hardware/arm/sp804/register.h"
#include "adapters/hardware/mmio.h"
#include "lh/numeric/fixed/types.h"
#include "lh/types/boolean.h"

lh_bool_t
cnor_sp804_program(void *context, lh_uint32_t frequency_hz)
{
    cnor_sp804_t *timer = context;
    if (!timer || !frequency_hz || frequency_hz > timer->input_hz)
    {
        return LH_FALSE;
    }
    lh_uint32_t period = timer->input_hz / frequency_hz;
    cnor_sp804_stop(timer);
    cnor_mmio_write32(timer->base + CNOR_SP804_LOAD, period);
    cnor_mmio_write32(timer->base + CNOR_SP804_CONTROL, CNOR_SP804_32_BIT | CNOR_SP804_IRQ_ENABLE |
                                                            CNOR_SP804_PERIODIC |
                                                            CNOR_SP804_ENABLE);
    return LH_TRUE;
}

void
cnor_sp804_stop(void *context)
{
    cnor_sp804_t *timer = context;
    cnor_mmio_write32(timer->base + CNOR_SP804_CONTROL, 0);
    cnor_mmio_write32(timer->base + CNOR_SP804_INTERRUPT_CLEAR, CNOR_SP804_CLEAR);
}

lh_bool_t
cnor_sp804_acknowledge(cnor_sp804_t *timer)
{
    if (!cnor_mmio_read32(timer->base + CNOR_SP804_MASKED_STATUS))
    {
        return LH_FALSE;
    }
    cnor_mmio_write32(timer->base + CNOR_SP804_INTERRUPT_CLEAR, CNOR_SP804_CLEAR);
    return LH_TRUE;
}
