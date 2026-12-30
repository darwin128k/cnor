/**
 * @file
 * @brief Program the PIT and control its interrupt mask.
 */
#include "adapters/hardware/x86/pit/pit.h"
#include "adapters/hardware/x86/irq/register.h"
#include "adapters/hardware/x86/port.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_x86_pit_program(void *context, cnor_uint32_t frequency_hz)
{
    (void)context;
    if (!frequency_hz)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t divisor = CNOR_X86_PIT_INPUT_HZ / frequency_hz;
    if (divisor < CNOR_X86_PIT_DIVISOR_MIN || divisor > CNOR_X86_PIT_DIVISOR_MAX)
    {
        return CNOR_FALSE;
    }
    cnor_x86_port_write8(CNOR_X86_PIT_CONTROL, CNOR_X86_PIT_RATE_MODE);
    cnor_x86_port_write8(CNOR_X86_PIT_PORT, (cnor_uint8_t)divisor);
    cnor_x86_port_write8(CNOR_X86_PIT_PORT,
                         (cnor_uint8_t)(divisor >> CNOR_X86_PIT_DIVISOR_BYTE_BITS));
    cnor_uint8_t mask = cnor_x86_port_read8(CNOR_X86_PIC_MASTER_DATA);
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, (cnor_uint8_t)(mask & ~CNOR_X86_PIT_IRQ_MASK));
    return CNOR_TRUE;
}

void
cnor_x86_pit_stop(void *context)
{
    (void)context;
    cnor_uint8_t mask = cnor_x86_port_read8(CNOR_X86_PIC_MASTER_DATA);
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, (cnor_uint8_t)(mask | CNOR_X86_PIT_IRQ_MASK));
}
