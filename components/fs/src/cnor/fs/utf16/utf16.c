/**
 * @file
 * @brief Native-order UTF-16 code unit conversion without allocation.
 */
#include "cnor/fs/utf16.h"
#include "lh/core/str/utf8.h"
#include "format.h"

lh_usize_t
cnor_fs_utf16_decode(const lh_u16_t *data, lh_usize_t size, lh_u32_t *scalar)
{
    if (!data || !size || !scalar)
    {
        return 0;
    }
    lh_u32_t value = data[0];
    if (value >= CNOR_FS_UTF16_SURROGATE_LOW && value <= CNOR_FS_UTF16_SURROGATE_END)
    {
        return 0;
    }
    if (value >= CNOR_FS_UTF16_SURROGATE_HIGH && value < CNOR_FS_UTF16_SURROGATE_LOW)
    {
        if (size < 2u || data[1] < CNOR_FS_UTF16_SURROGATE_LOW ||
            data[1] > CNOR_FS_UTF16_SURROGATE_END)
        {
            return 0;
        }
        *scalar = CNOR_FS_UTF16_SUPPLEMENTARY +
                  ((value - CNOR_FS_UTF16_SURROGATE_HIGH) << CNOR_FS_UTF16_SURROGATE_BITS) +
                  (data[1] - CNOR_FS_UTF16_SURROGATE_LOW);
        return 2u;
    }
    *scalar = value;
    return 1u;
}

lh_usize_t
cnor_fs_utf16_encode(lh_u32_t scalar, lh_u16_t *data, lh_usize_t capacity)
{
    if (!data || !capacity || scalar > CNOR_FS_UTF16_SCALAR_MAX ||
        (scalar >= CNOR_FS_UTF16_SURROGATE_HIGH && scalar <= CNOR_FS_UTF16_SURROGATE_END))
    {
        return 0;
    }
    if (scalar < CNOR_FS_UTF16_SUPPLEMENTARY)
    {
        data[0] = (lh_u16_t)scalar;
        return 1u;
    }
    if (capacity < 2u)
    {
        return 0;
    }
    scalar -= CNOR_FS_UTF16_SUPPLEMENTARY;
    data[0] = (lh_u16_t)(CNOR_FS_UTF16_SURROGATE_HIGH + (scalar >> CNOR_FS_UTF16_SURROGATE_BITS));
    data[1] = (lh_u16_t)(CNOR_FS_UTF16_SURROGATE_LOW + (scalar & CNOR_FS_UTF16_SURROGATE_MASK));
    return 2u;
}

lh_usize_t
cnor_fs_utf16_to_utf8(const lh_u16_t *units, lh_usize_t count, lh_u8_t *data, lh_usize_t capacity)
{
    if (!count)
    {
        return 0;
    }
    if (!units || !data || !capacity)
    {
        return 0;
    }
    /* Measure first, so a rejected range never leaves partial output. */
    lh_char_t measured[CNOR_FS_UTF16_UTF8_BYTES];
    lh_usize_t needed = 0;
    lh_usize_t index = 0;
    while (index < count)
    {
        lh_u32_t scalar;
        lh_usize_t used = cnor_fs_utf16_decode(units + index, count - index, &scalar);
        if (!used)
        {
            return 0;
        }
        lh_usize_t written = lh_str_utf8_encode(measured, CNOR_FS_UTF16_UTF8_BYTES, scalar);
        if (!written || written > capacity - needed)
        {
            return 0;
        }
        needed += written;
        index += used;
    }
    lh_usize_t position = 0;
    index = 0;
    /* The measuring pass already rejected every bad unit. The second pass
     * still checks the decoder, so it never encodes an unset scalar. */
    while (index < count)
    {
        lh_u32_t scalar = 0;
        lh_usize_t used = cnor_fs_utf16_decode(units + index, count - index, &scalar);
        if (!used)
        {
            return 0;
        }
        lh_usize_t written =
            lh_str_utf8_encode((lh_char_t *)data + position, CNOR_FS_UTF16_UTF8_BYTES, scalar);
        if (!written)
        {
            return 0;
        }
        position += written;
        index += used;
    }
    return position;
}
