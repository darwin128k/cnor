/**
 * @file
 * @brief Read and write fixed-width integers using byte operations.
 */
#include "lh/numeric/fixed/limits.h"
#include "lh/bit/endian.h"

lh_uint16_t
lh_bit_endian_read_le16(const lh_uint8_t *bytes)
{
    return (lh_uint16_t)((lh_uint16_t)bytes[0] | ((lh_uint16_t)bytes[1] << LH_CHAR_BITS));
}

void
lh_bit_endian_write_le16(lh_uint8_t *bytes, lh_uint16_t value)
{
    bytes[0] = (lh_uint8_t)value;
    bytes[1] = (lh_uint8_t)(value >> LH_CHAR_BITS);
}

lh_uint32_t
lh_bit_endian_read_le32(const lh_uint8_t *bytes)
{
    return (lh_uint32_t)lh_bit_endian_read_le16(bytes) |
           ((lh_uint32_t)lh_bit_endian_read_le16(bytes + sizeof(lh_uint16_t))
            << (sizeof(lh_uint16_t) * LH_CHAR_BITS));
}

void
lh_bit_endian_write_le32(lh_uint8_t *bytes, lh_uint32_t value)
{
    lh_bit_endian_write_le16(bytes, (lh_uint16_t)value);
    lh_bit_endian_write_le16(bytes + sizeof(lh_uint16_t),
                             (lh_uint16_t)(value >> (sizeof(lh_uint16_t) * LH_CHAR_BITS)));
}

lh_uint64_t
lh_bit_endian_read_le64(const lh_uint8_t *bytes)
{
    return (lh_uint64_t)lh_bit_endian_read_le32(bytes) |
           ((lh_uint64_t)lh_bit_endian_read_le32(bytes + sizeof(lh_uint32_t))
            << (sizeof(lh_uint32_t) * LH_CHAR_BITS));
}

void
lh_bit_endian_write_le64(lh_uint8_t *bytes, lh_uint64_t value)
{
    lh_bit_endian_write_le32(bytes, (lh_uint32_t)value);
    lh_bit_endian_write_le32(bytes + sizeof(lh_uint32_t),
                             (lh_uint32_t)(value >> (sizeof(lh_uint32_t) * LH_CHAR_BITS)));
}

lh_uint16_t
lh_bit_endian_read_be16(const lh_uint8_t *bytes)
{
    return (lh_uint16_t)((lh_uint16_t)bytes[1] | ((lh_uint16_t)bytes[0] << LH_CHAR_BITS));
}

void
lh_bit_endian_write_be16(lh_uint8_t *bytes, lh_uint16_t value)
{
    bytes[1] = (lh_uint8_t)value;
    bytes[0] = (lh_uint8_t)(value >> LH_CHAR_BITS);
}

lh_uint32_t
lh_bit_endian_read_be32(const lh_uint8_t *bytes)
{
    return (lh_uint32_t)lh_bit_endian_read_be16(bytes + sizeof(lh_uint16_t)) |
           ((lh_uint32_t)lh_bit_endian_read_be16(bytes) << (sizeof(lh_uint16_t) * LH_CHAR_BITS));
}

void
lh_bit_endian_write_be32(lh_uint8_t *bytes, lh_uint32_t value)
{
    lh_bit_endian_write_be16(bytes + sizeof(lh_uint16_t), (lh_uint16_t)value);
    lh_bit_endian_write_be16(bytes, (lh_uint16_t)(value >> (sizeof(lh_uint16_t) * LH_CHAR_BITS)));
}

lh_uint64_t
lh_bit_endian_read_be64(const lh_uint8_t *bytes)
{
    return (lh_uint64_t)lh_bit_endian_read_be32(bytes + sizeof(lh_uint32_t)) |
           ((lh_uint64_t)lh_bit_endian_read_be32(bytes) << (sizeof(lh_uint32_t) * LH_CHAR_BITS));
}

void
lh_bit_endian_write_be64(lh_uint8_t *bytes, lh_uint64_t value)
{
    lh_bit_endian_write_be32(bytes + sizeof(lh_uint32_t), (lh_uint32_t)value);
    lh_bit_endian_write_be32(bytes, (lh_uint32_t)(value >> (sizeof(lh_uint32_t) * LH_CHAR_BITS)));
}
