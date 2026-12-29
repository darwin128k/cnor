/**
 * @file
 * @brief Basic native 32-bit memory-mapped register access.
 */
#ifndef CNOR_HARDWARE_MMIO_H
#define CNOR_HARDWARE_MMIO_H
#include <stdint.h>

/**
 * @brief Read an accessible, aligned 32-bit device register.
 * @param[in] address Native mapped register address.
 * @return Register value.
 */
uint32_t
cnor_mmio_read32(uintptr_t address);

/**
 * @brief Write an accessible, aligned 32-bit device register.
 * @param[in] address Native mapped register address.
 * @param[in] value Register value.
 */
void
cnor_mmio_write32(uintptr_t address, uint32_t value);
#endif
