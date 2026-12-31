/**
 * @file
 * @brief Volatile access on a native strongly ordered device mapping.
 */
#include "adapters/hardware/mmio.h"
#include "lh/numeric/fixed/types.h"
#include "lh/address/types.h"

lh_uint32_t
cnor_mmio_read32(lh_uintptr_t address)
{
    return *(volatile lh_uint32_t *)address;
}

void
cnor_mmio_write32(lh_uintptr_t address, lh_uint32_t value)
{
    *(volatile lh_uint32_t *)address = value;
}
