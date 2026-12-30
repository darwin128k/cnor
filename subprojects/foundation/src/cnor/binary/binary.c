/**
 * @file
 * @brief Read and write fixed-width integers using byte operations.
 */
#include "cnor/binary.h"
/**
 * @brief Width of the exact-width uint8_t octet.
 */
#ifndef CNOR_BINARY_OCTET_BITS
#    define CNOR_BINARY_OCTET_BITS 8u
#endif
#if CNOR_BINARY_OCTET_BITS != 8u
#    error "CNOR binary encoding requires eight-bit octets"
#endif

uint16_t
cnor_binary_read_le16(const uint8_t *bytes)
{
    return (uint16_t)((uint16_t)bytes[0] | ((uint16_t)bytes[1] << CNOR_BINARY_OCTET_BITS));
}

void
cnor_binary_write_le16(uint8_t *bytes, uint16_t value)
{
    bytes[0] = (uint8_t)value;
    bytes[1] = (uint8_t)(value >> CNOR_BINARY_OCTET_BITS);
}

uint32_t
cnor_binary_read_le32(const uint8_t *bytes)
{
    return (uint32_t)cnor_binary_read_le16(bytes) |
           ((uint32_t)cnor_binary_read_le16(bytes + sizeof(uint16_t))
            << (sizeof(uint16_t) * CNOR_BINARY_OCTET_BITS));
}

void
cnor_binary_write_le32(uint8_t *bytes, uint32_t value)
{
    cnor_binary_write_le16(bytes, (uint16_t)value);
    cnor_binary_write_le16(bytes + sizeof(uint16_t),
                           (uint16_t)(value >> (sizeof(uint16_t) * CNOR_BINARY_OCTET_BITS)));
}

uint64_t
cnor_binary_read_le64(const uint8_t *bytes)
{
    return (uint64_t)cnor_binary_read_le32(bytes) |
           ((uint64_t)cnor_binary_read_le32(bytes + sizeof(uint32_t))
            << (sizeof(uint32_t) * CNOR_BINARY_OCTET_BITS));
}

void
cnor_binary_write_le64(uint8_t *bytes, uint64_t value)
{
    cnor_binary_write_le32(bytes, (uint32_t)value);
    cnor_binary_write_le32(bytes + sizeof(uint32_t),
                           (uint32_t)(value >> (sizeof(uint32_t) * CNOR_BINARY_OCTET_BITS)));
}

uint16_t
cnor_binary_read_be16(const uint8_t *bytes)
{
    return (uint16_t)((uint16_t)bytes[1] | ((uint16_t)bytes[0] << CNOR_BINARY_OCTET_BITS));
}

void
cnor_binary_write_be16(uint8_t *bytes, uint16_t value)
{
    bytes[1] = (uint8_t)value;
    bytes[0] = (uint8_t)(value >> CNOR_BINARY_OCTET_BITS);
}

uint32_t
cnor_binary_read_be32(const uint8_t *bytes)
{
    return (uint32_t)cnor_binary_read_be16(bytes + sizeof(uint16_t)) |
           ((uint32_t)cnor_binary_read_be16(bytes) << (sizeof(uint16_t) * CNOR_BINARY_OCTET_BITS));
}

void
cnor_binary_write_be32(uint8_t *bytes, uint32_t value)
{
    cnor_binary_write_be16(bytes + sizeof(uint16_t), (uint16_t)value);
    cnor_binary_write_be16(bytes, (uint16_t)(value >> (sizeof(uint16_t) * CNOR_BINARY_OCTET_BITS)));
}

uint64_t
cnor_binary_read_be64(const uint8_t *bytes)
{
    return (uint64_t)cnor_binary_read_be32(bytes + sizeof(uint32_t)) |
           ((uint64_t)cnor_binary_read_be32(bytes) << (sizeof(uint32_t) * CNOR_BINARY_OCTET_BITS));
}

void
cnor_binary_write_be64(uint8_t *bytes, uint64_t value)
{
    cnor_binary_write_be32(bytes + sizeof(uint32_t), (uint32_t)value);
    cnor_binary_write_be32(bytes, (uint32_t)(value >> (sizeof(uint32_t) * CNOR_BINARY_OCTET_BITS)));
}
