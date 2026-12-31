/**
 * @file
 * @brief Volatile access on a native strongly ordered device mapping.
 */
#include "adapters/hardware/mmio.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/addr.h"

lh_u32_t
cnor_mmio_read32(lh_uaddr_t address)
{
    return *(volatile lh_u32_t *)address;
}

void
cnor_mmio_write32(lh_uaddr_t address, lh_u32_t value)
{
    *(volatile lh_u32_t *)address = value;
}
