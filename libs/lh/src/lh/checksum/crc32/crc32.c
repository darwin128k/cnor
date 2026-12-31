/**
 * @file
 * @brief Reflected CRC-32 checksum over ordinary byte ranges.
 */
#include "lh/checksum/crc32.h"

lh_uint32_t
lh_checksum_crc32_init(void)
{
    return LH_CHECKSUM_CRC32_INITIAL;
}

lh_uint32_t
lh_checksum_crc32_update(lh_uint32_t crc, const lh_uint8_t *data, lh_size_t size)
{
    if (!data)
    {
        return crc;
    }
    for (lh_size_t i = 0; i < size; ++i)
    {
        crc ^= data[i];
        for (lh_uint32_t bit = 0; bit < LH_CHECKSUM_CRC32_BITS; ++bit)
        {
            lh_uint32_t mask = (lh_uint32_t)0u - (crc & 1u);
            crc = (crc >> 1u) ^ (LH_CHECKSUM_CRC32_POLYNOMIAL & mask);
        }
    }
    return crc;
}

lh_uint32_t
lh_checksum_crc32_final(lh_uint32_t crc)
{
    return crc ^ LH_CHECKSUM_CRC32_XOR_OUT;
}

lh_uint32_t
lh_checksum_crc32(const lh_uint8_t *data, lh_size_t size)
{
    return lh_checksum_crc32_final(lh_checksum_crc32_update(lh_checksum_crc32_init(), data, size));
}
