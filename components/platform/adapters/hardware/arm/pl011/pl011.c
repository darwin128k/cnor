/**
 * @file
 * @brief PL011 polling serial operations.
 */
#include "adapters/hardware/arm/pl011/pl011.h"
#include "adapters/hardware/arm/pl011/register.h"
#include "adapters/hardware/mmio.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

void
cnor_pl011_init(cnor_pl011_t *uart, lh_u32_t integer, lh_u32_t fraction)
{
    cnor_mmio_write32(uart->base + CNOR_PL011_CONTROL, 0);
    cnor_mmio_write32(uart->base + CNOR_PL011_MASK, 0);
    cnor_mmio_write32(uart->base + CNOR_PL011_CLEAR, CNOR_PL011_CLEAR_ALL);
    cnor_mmio_write32(uart->base + CNOR_PL011_INTEGER, integer);
    cnor_mmio_write32(uart->base + CNOR_PL011_FRACTION, fraction);
    cnor_mmio_write32(uart->base + CNOR_PL011_LINE, CNOR_PL011_LINE_8_FIFO);
    cnor_mmio_write32(uart->base + CNOR_PL011_CONTROL, CNOR_PL011_ENABLE);
}

lh_bool_t
cnor_pl011_write(void *context, const char *data, lh_usize_t size)
{
    cnor_pl011_t *uart = context;
    if (!uart || (!data && size))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < size; ++i)
    {
        unsigned polls = CNOR_PL011_POLL_LIMIT;
        while (cnor_mmio_read32(uart->base + CNOR_PL011_FLAGS) & CNOR_PL011_TX_FULL)
        {
            if (!polls--)
            {
                return lh_bool_false;
            }
        }
        cnor_mmio_write32(uart->base + CNOR_PL011_DATA, (lh_u8_t)data[i]);
    }
    return lh_bool_true;
}
