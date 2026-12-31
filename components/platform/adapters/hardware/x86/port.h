/**
 * @file
 * @brief Native x86 I/O port backend, not a portable API.
 */
#ifndef CNOR_X86_PORT_H
#define CNOR_X86_PORT_H

#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Read a byte from an x86 I/O port.
 * @param[in] port Port address.
 * @return Byte read from the port.
 */
lh_u8_t
cnor_x86_port_read8(lh_u16_t port);

/**
 * @brief Write a byte to an x86 I/O port.
 * @param[in] port Port address.
 * @param[in] value Byte to write.
 */
void
cnor_x86_port_write8(lh_u16_t port, lh_u8_t value);
/**
 * @brief Read a word from an x86 I/O port.
 * @param[in] port Port address.
 * @return Word read from the port.
 */
lh_u16_t
cnor_x86_port_read16(lh_u16_t port);

/**
 * @brief Write a word to an x86 I/O port.
 * @param[in] port Port address.
 * @param[in] value Word to write.
 */
void
cnor_x86_port_write16(lh_u16_t port, lh_u16_t value);
/**
 * @brief Write a double word to an x86 I/O port.
 * @param[in] port Port address.
 * @param[in] value 32-bit value to write.
 */
void
cnor_x86_port_write32(lh_u16_t port, lh_u32_t value);

#endif /* CNOR_X86_PORT_H */
