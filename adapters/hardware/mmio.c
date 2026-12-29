/**
 * @file
 * @brief Volatile access on a native strongly ordered device mapping.
 */
#include "adapters/hardware/mmio.h"

uint32_t
cnor_mmio_read32(uintptr_t address)
{
    return *(volatile uint32_t *)address;
}

void
cnor_mmio_write32(uintptr_t address, uint32_t value)
{
    *(volatile uint32_t *)address = value;
}
