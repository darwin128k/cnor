/**
 * @file
 * @brief Reflected CRC-32 checksum over ordinary byte ranges.
 */
#include "cnor/checksum/crc32.h"

cnor_uint32_t
cnor_checksum_crc32_init(void)
{
    return CNOR_CHECKSUM_CRC32_INITIAL;
}

cnor_uint32_t
cnor_checksum_crc32_update(cnor_uint32_t crc, const cnor_uint8_t *data, cnor_size_t size)
{
    if (!data)
    {
        return crc;
    }
    for (cnor_size_t i = 0; i < size; ++i)
    {
        crc ^= data[i];
        for (cnor_uint32_t bit = 0; bit < CNOR_CHECKSUM_CRC32_BITS; ++bit)
        {
            cnor_uint32_t mask = (cnor_uint32_t)0u - (crc & 1u);
            crc = (crc >> 1u) ^ (CNOR_CHECKSUM_CRC32_POLYNOMIAL & mask);
        }
    }
    return crc;
}

cnor_uint32_t
cnor_checksum_crc32_final(cnor_uint32_t crc)
{
    return crc ^ CNOR_CHECKSUM_CRC32_XOR_OUT;
}

cnor_uint32_t
cnor_checksum_crc32(const cnor_uint8_t *data, cnor_size_t size)
{
    return cnor_checksum_crc32_final(
        cnor_checksum_crc32_update(cnor_checksum_crc32_init(), data, size));
}
