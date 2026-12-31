/**
 * @file
 * @brief Read and write fixed-width integers using byte operations.
 */
#include "cnor/binary.h"

cnor_uint16_t
cnor_binary_read_le16(const cnor_uint8_t *bytes)
{
    return (cnor_uint16_t)((cnor_uint16_t)bytes[0] | ((cnor_uint16_t)bytes[1] << CNOR_CHAR_BITS));
}

void
cnor_binary_write_le16(cnor_uint8_t *bytes, cnor_uint16_t value)
{
    bytes[0] = (cnor_uint8_t)value;
    bytes[1] = (cnor_uint8_t)(value >> CNOR_CHAR_BITS);
}

cnor_uint32_t
cnor_binary_read_le32(const cnor_uint8_t *bytes)
{
    return (cnor_uint32_t)cnor_binary_read_le16(bytes) |
           ((cnor_uint32_t)cnor_binary_read_le16(bytes + sizeof(cnor_uint16_t))
            << (sizeof(cnor_uint16_t) * CNOR_CHAR_BITS));
}

void
cnor_binary_write_le32(cnor_uint8_t *bytes, cnor_uint32_t value)
{
    cnor_binary_write_le16(bytes, (cnor_uint16_t)value);
    cnor_binary_write_le16(bytes + sizeof(cnor_uint16_t),
                           (cnor_uint16_t)(value >> (sizeof(cnor_uint16_t) * CNOR_CHAR_BITS)));
}

cnor_uint64_t
cnor_binary_read_le64(const cnor_uint8_t *bytes)
{
    return (cnor_uint64_t)cnor_binary_read_le32(bytes) |
           ((cnor_uint64_t)cnor_binary_read_le32(bytes + sizeof(cnor_uint32_t))
            << (sizeof(cnor_uint32_t) * CNOR_CHAR_BITS));
}

void
cnor_binary_write_le64(cnor_uint8_t *bytes, cnor_uint64_t value)
{
    cnor_binary_write_le32(bytes, (cnor_uint32_t)value);
    cnor_binary_write_le32(bytes + sizeof(cnor_uint32_t),
                           (cnor_uint32_t)(value >> (sizeof(cnor_uint32_t) * CNOR_CHAR_BITS)));
}

cnor_uint16_t
cnor_binary_read_be16(const cnor_uint8_t *bytes)
{
    return (cnor_uint16_t)((cnor_uint16_t)bytes[1] | ((cnor_uint16_t)bytes[0] << CNOR_CHAR_BITS));
}

void
cnor_binary_write_be16(cnor_uint8_t *bytes, cnor_uint16_t value)
{
    bytes[1] = (cnor_uint8_t)value;
    bytes[0] = (cnor_uint8_t)(value >> CNOR_CHAR_BITS);
}

cnor_uint32_t
cnor_binary_read_be32(const cnor_uint8_t *bytes)
{
    return (cnor_uint32_t)cnor_binary_read_be16(bytes + sizeof(cnor_uint16_t)) |
           ((cnor_uint32_t)cnor_binary_read_be16(bytes)
            << (sizeof(cnor_uint16_t) * CNOR_CHAR_BITS));
}

void
cnor_binary_write_be32(cnor_uint8_t *bytes, cnor_uint32_t value)
{
    cnor_binary_write_be16(bytes + sizeof(cnor_uint16_t), (cnor_uint16_t)value);
    cnor_binary_write_be16(bytes,
                           (cnor_uint16_t)(value >> (sizeof(cnor_uint16_t) * CNOR_CHAR_BITS)));
}

cnor_uint64_t
cnor_binary_read_be64(const cnor_uint8_t *bytes)
{
    return (cnor_uint64_t)cnor_binary_read_be32(bytes + sizeof(cnor_uint32_t)) |
           ((cnor_uint64_t)cnor_binary_read_be32(bytes)
            << (sizeof(cnor_uint32_t) * CNOR_CHAR_BITS));
}

void
cnor_binary_write_be64(cnor_uint8_t *bytes, cnor_uint64_t value)
{
    cnor_binary_write_be32(bytes + sizeof(cnor_uint32_t), (cnor_uint32_t)value);
    cnor_binary_write_be32(bytes,
                           (cnor_uint32_t)(value >> (sizeof(cnor_uint32_t) * CNOR_CHAR_BITS)));
}
