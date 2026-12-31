/**
 * @file
 * @brief Byte range checks without a hosted library.
 */
#include "cnor/bytes.h"
#include "lh/core/byte.h"

lh_bool_t
cnor_bytes_is_zero(const void *data, lh_usize_t size)
{
    const lh_byte_t *bytes = data;
    if (size && !bytes)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < size; ++i)
    {
        if (bytes[i])
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}
