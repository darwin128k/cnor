/**
 * @file
 * @brief Program the PIT and control its interrupt mask.
 */
#include "adapters/hardware/x86/pit/pit.h"
#include "adapters/hardware/x86/irq/register.h"
#include "adapters/hardware/x86/port.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_x86_pit_program(void *context, lh_u32_t frequency_hz)
{
    (void)context;
    if (!frequency_hz)
    {
        return lh_bool_false;
    }
    lh_u32_t divisor = CNOR_X86_PIT_INPUT_HZ / frequency_hz;
    if (divisor < CNOR_X86_PIT_DIVISOR_MIN || divisor > CNOR_X86_PIT_DIVISOR_MAX)
    {
        return lh_bool_false;
    }
    cnor_x86_port_write8(CNOR_X86_PIT_CONTROL, CNOR_X86_PIT_RATE_MODE);
    cnor_x86_port_write8(CNOR_X86_PIT_PORT, (lh_u8_t)divisor);
    cnor_x86_port_write8(CNOR_X86_PIT_PORT, (lh_u8_t)(divisor >> CNOR_X86_PIT_DIVISOR_BYTE_BITS));
    lh_u8_t mask = cnor_x86_port_read8(CNOR_X86_PIC_MASTER_DATA);
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, (lh_u8_t)(mask & ~CNOR_X86_PIT_IRQ_MASK));
    return lh_bool_true;
}

void
cnor_x86_pit_stop(void *context)
{
    (void)context;
    lh_u8_t mask = cnor_x86_port_read8(CNOR_X86_PIC_MASTER_DATA);
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, (lh_u8_t)(mask | CNOR_X86_PIT_IRQ_MASK));
}
