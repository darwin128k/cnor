/**
 * @file
 * @brief Program the modeled DB2010 TIMER1 independently of the scheduler.
 */
#include "adapters/hardware/db2010/timer/timer.h"
#include "adapters/hardware/db2010/timer/register.h"
#include "adapters/hardware/mmio.h"
#include <stdint.h>
#include <stdbool.h>

bool
cnor_db2010_timer_program(void *context, uint32_t frequency_hz)
{
    (void)context;
    if (!frequency_hz || CNOR_DB2010_TIMER_INPUT_HZ % frequency_hz)
    {
        return false;
    }
    cnor_mmio_write32(CNOR_DB2010_TIMER_CONTROL, 0);
    cnor_mmio_write32(CNOR_DB2010_TIMER_LOAD, CNOR_DB2010_TIMER_INPUT_HZ / frequency_hz - 1u);
    cnor_mmio_write32(CNOR_DB2010_TIMER_CONTROL, CNOR_DB2010_TIMER_ENABLE);
    return true;
}

void
cnor_db2010_timer_stop(void *context)
{
    (void)context;
    cnor_mmio_write32(CNOR_DB2010_TIMER_CONTROL, 0);
}
