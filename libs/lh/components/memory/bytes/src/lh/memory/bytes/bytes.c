/**
 * @file
 * @brief Byte operations without allocation or hosted libc.
 */
#include "lh/memory/bytes.h"

void
lh_memory_bytes_copy(void *destination, const void *source, lh_size_t size)
{
    unsigned char *out = destination;
    const unsigned char *in = source;
    for (lh_size_t i = 0; i < size; ++i)
    {
        out[i] = in[i];
    }
}

void
lh_memory_bytes_fill(void *data, lh_uint8_t value, lh_size_t size)
{
    unsigned char *bytes = data;
    for (lh_size_t i = 0; i < size; ++i)
    {
        bytes[i] = value;
    }
}

lh_bool_t
lh_memory_bytes_is_zero(const void *data, lh_size_t size)
{
    const unsigned char *bytes = data;
    if (size && !bytes)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < size; ++i)
    {
        if (bytes[i])
        {
            return LH_FALSE;
        }
    }
    return LH_TRUE;
}

lh_bool_t
lh_memory_bytes_equal(const void *left, const void *right, lh_size_t size)
{
    const unsigned char *first = left;
    const unsigned char *second = right;
    if (!size)
    {
        return LH_TRUE;
    }
    if (!first || !second)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < size; ++i)
    {
        if (first[i] != second[i])
        {
            return LH_FALSE;
        }
    }
    return LH_TRUE;
}
