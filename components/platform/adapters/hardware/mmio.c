/**
 * @file
 * @brief Volatile access on a native strongly ordered device mapping.
 */
#include "adapters/hardware/mmio.h"
#include "cnor/types/numeric.h"
#include "cnor/types/address.h"

cnor_uint32_t
cnor_mmio_read32(cnor_uintptr_t address)
{
    return *(volatile cnor_uint32_t *)address;
}

void
cnor_mmio_write32(cnor_uintptr_t address, cnor_uint32_t value)
{
    *(volatile cnor_uint32_t *)address = value;
}
