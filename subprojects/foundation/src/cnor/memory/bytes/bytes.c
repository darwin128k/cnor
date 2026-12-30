/**
 * @file
 * @brief Byte operations without allocation or hosted libc.
 */
#include "cnor/memory/bytes.h"

void
cnor_memory_bytes_copy(void *destination, const void *source, size_t size)
{
    unsigned char *out = destination;
    const unsigned char *in = source;
    for (size_t i = 0; i < size; ++i)
    {
        out[i] = in[i];
    }
}

void
cnor_memory_bytes_fill(void *data, uint8_t value, size_t size)
{
    unsigned char *bytes = data;
    for (size_t i = 0; i < size; ++i)
    {
        bytes[i] = value;
    }
}

bool
cnor_memory_bytes_is_zero(const void *data, size_t size)
{
    const unsigned char *bytes = data;
    if (size && !bytes)
    {
        return false;
    }
    for (size_t i = 0; i < size; ++i)
    {
        if (bytes[i])
        {
            return false;
        }
    }
    return true;
}
