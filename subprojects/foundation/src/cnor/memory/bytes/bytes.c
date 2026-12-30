/**
 * @file
 * @brief Byte operations without allocation or hosted libc.
 */
#include "cnor/memory/bytes.h"

void
cnor_memory_bytes_copy(void *destination, const void *source, cnor_size_t size)
{
    unsigned char *out = destination;
    const unsigned char *in = source;
    for (cnor_size_t i = 0; i < size; ++i)
    {
        out[i] = in[i];
    }
}

void
cnor_memory_bytes_fill(void *data, cnor_uint8_t value, cnor_size_t size)
{
    unsigned char *bytes = data;
    for (cnor_size_t i = 0; i < size; ++i)
    {
        bytes[i] = value;
    }
}

cnor_bool_t
cnor_memory_bytes_is_zero(const void *data, cnor_size_t size)
{
    const unsigned char *bytes = data;
    if (size && !bytes)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < size; ++i)
    {
        if (bytes[i])
        {
            return CNOR_FALSE;
        }
    }
    return CNOR_TRUE;
}
