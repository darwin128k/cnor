/**
 * @file
 * @brief Native-order UTF-16 code unit conversion without allocation.
 */
#include "lh/str/utf16.h"
#include "lh/str/utf8.h"
#include "lh/str/unicode/scalar.h"
#include "format.h"

lh_size_t
lh_str_utf16_decode(const lh_uint16_t *data, lh_size_t size, lh_uint32_t *scalar)
{
    if (!data || !size || !scalar)
    {
        return 0;
    }
    lh_uint32_t value = data[0];
    if (value >= LH_STR_UNICODE_SURROGATE_LOW && value <= LH_STR_UNICODE_SURROGATE_END)
    {
        return 0;
    }
    if (value >= LH_STR_UNICODE_SURROGATE_HIGH && value < LH_STR_UNICODE_SURROGATE_LOW)
    {
        if (size < 2u || data[1] < LH_STR_UNICODE_SURROGATE_LOW ||
            data[1] > LH_STR_UNICODE_SURROGATE_END)
        {
            return 0;
        }
        *scalar = LH_STR_UNICODE_UTF16_SUPPLEMENTARY +
                  ((value - LH_STR_UNICODE_SURROGATE_HIGH) << LH_STR_UTF16_SURROGATE_BITS) +
                  (data[1] - LH_STR_UNICODE_SURROGATE_LOW);
        return 2u;
    }
    *scalar = value;
    return 1u;
}

lh_size_t
lh_str_utf16_encode(lh_uint32_t scalar, lh_uint16_t *data, lh_size_t capacity)
{
    if (!data || !capacity || scalar > LH_STR_UNICODE_MAX ||
        (scalar >= LH_STR_UNICODE_SURROGATE_HIGH && scalar <= LH_STR_UNICODE_SURROGATE_END))
    {
        return 0;
    }
    if (scalar < LH_STR_UNICODE_UTF16_SUPPLEMENTARY)
    {
        data[0] = (lh_uint16_t)scalar;
        return 1u;
    }
    if (capacity < 2u)
    {
        return 0;
    }
    scalar -= LH_STR_UNICODE_UTF16_SUPPLEMENTARY;
    data[0] =
        (lh_uint16_t)(LH_STR_UNICODE_SURROGATE_HIGH + (scalar >> LH_STR_UTF16_SURROGATE_BITS));
    data[1] = (lh_uint16_t)(LH_STR_UNICODE_SURROGATE_LOW + (scalar & LH_STR_UTF16_SURROGATE_MASK));
    return 2u;
}

lh_size_t
lh_str_utf16_to_utf8(const lh_uint16_t *units, lh_size_t count, lh_uint8_t *data,
                     lh_size_t capacity)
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
    lh_uint8_t measured[LH_STR_UTF8_MAX_BYTES];
    lh_size_t needed = 0;
    lh_size_t index = 0;
    while (index < count)
    {
        lh_uint32_t scalar;
        lh_size_t used = lh_str_utf16_decode(units + index, count - index, &scalar);
        if (!used)
        {
            return 0;
        }
        lh_size_t written = lh_str_utf8_encode(scalar, measured, sizeof(measured));
        if (!written || written > capacity - needed)
        {
            return 0;
        }
        needed += written;
        index += used;
    }
    lh_size_t position = 0;
    index = 0;
    /* The measuring pass already rejected every bad unit. The second pass
     * still checks the decoder, so it never encodes an unset scalar. */
    while (index < count)
    {
        lh_uint32_t scalar = 0;
        lh_size_t used = lh_str_utf16_decode(units + index, count - index, &scalar);
        if (!used)
        {
            return 0;
        }
        lh_size_t written = lh_str_utf8_encode(scalar, data + position, capacity - position);
        if (!written)
        {
            return 0;
        }
        position += written;
        index += used;
    }
    return position;
}
