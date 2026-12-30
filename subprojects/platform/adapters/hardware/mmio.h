/**
 * @file
 * @brief Basic native 32-bit memory-mapped register access.
 */
#ifndef CNOR_HARDWARE_MMIO_H
#define CNOR_HARDWARE_MMIO_H

#include "cnor/types/numeric.h"
#include "cnor/types/address.h"

/**
 * @brief Read an accessible, aligned 32-bit device register.
 * @param[in] address Native mapped register address.
 * @return Register value.
 */
cnor_uint32_t
cnor_mmio_read32(cnor_uintptr_t address);

/**
 * @brief Write an accessible, aligned 32-bit device register.
 * @param[in] address Native mapped register address.
 * @param[in] value Register value.
 */
void
cnor_mmio_write32(cnor_uintptr_t address, cnor_uint32_t value);

#endif /* CNOR_HARDWARE_MMIO_H */
