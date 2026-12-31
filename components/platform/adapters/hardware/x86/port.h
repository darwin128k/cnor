/**
 * @file
 * @brief Native x86 I/O port backend, not a portable API.
 */
#ifndef CNOR_X86_PORT_H
#define CNOR_X86_PORT_H

#include "cnor/types/numeric.h"

/**
 * @brief Read a byte from an x86 I/O port.
 * @param[in] port Port address.
 * @return Byte read from the port.
 */
cnor_uint8_t
cnor_x86_port_read8(cnor_uint16_t port);

/**
 * @brief Write a byte to an x86 I/O port.
 * @param[in] port Port address.
 * @param[in] value Byte to write.
 */
void
cnor_x86_port_write8(cnor_uint16_t port, cnor_uint8_t value);
/**
 * @brief Write a double word to an x86 I/O port.
 * @param[in] port Port address.
 * @param[in] value 32-bit value to write.
 */
void
cnor_x86_port_write32(cnor_uint16_t port, cnor_uint32_t value);

#endif /* CNOR_X86_PORT_H */
