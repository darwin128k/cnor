/**
 * @file
 * @brief Strict shortest-form UTF-8 conversion with explicit extents.
 */
#include "lh/text/utf8.h"
#include "lh/text/unicode/scalar.h"
#include "format.h"

lh_size_t
lh_text_utf8_decode(const lh_uint8_t *data, lh_size_t size, lh_uint32_t *scalar)
{
    if (!data || !size || !scalar)
    {
        return 0;
    }
    lh_uint32_t value = data[0];
    lh_uint32_t minimum = 0;
    lh_size_t count = 1u;
    if (value <= LH_UNICODE_ASCII_MAX)
    {
        count = 1u;
    }
    else if (value >= LH_UNICODE_UTF8_TWO_MIN && value <= LH_UNICODE_UTF8_TWO_MAX)
    {
        value &= LH_UNICODE_UTF8_TWO_MASK;
        count = 2u;
        minimum = LH_UNICODE_UTF8_TWO_SCALAR;
    }
    else if (value >= LH_UNICODE_UTF8_THREE_MIN && value <= LH_UNICODE_UTF8_THREE_MAX)
    {
        value &= LH_UNICODE_UTF8_THREE_MASK;
        count = 3u;
        minimum = LH_UNICODE_UTF8_THREE_SCALAR;
    }
    else if (value >= LH_UNICODE_UTF8_FOUR_MIN && value <= LH_UNICODE_UTF8_FOUR_MAX)
    {
        value &= LH_UNICODE_UTF8_FOUR_MASK;
        count = 4u;
        minimum = LH_UNICODE_UTF16_SUPPLEMENTARY;
    }
    else
    {
        return 0;
    }
    if (count > size)
    {
        return 0;
    }
    for (lh_size_t i = 1u; i < count; ++i)
    {
        lh_uint8_t byte = data[i];
        if ((byte & LH_UNICODE_UTF8_CONT_MASK) != LH_UNICODE_UTF8_CONT_TAG)
        {
            return 0;
        }
        value = (value << LH_UNICODE_UTF8_CONT_BITS) | (byte & LH_UNICODE_UTF8_CONT_PAYLOAD);
    }
    if (value < minimum || value > LH_UNICODE_MAX ||
        (value >= LH_UNICODE_SURROGATE_HIGH && value <= LH_UNICODE_SURROGATE_END))
    {
        return 0;
    }
    *scalar = value;
    return count;
}

lh_size_t
lh_text_utf8_encode(lh_uint32_t scalar, lh_uint8_t *data, lh_size_t capacity)
{
    if (!data || scalar > LH_UNICODE_MAX ||
        (scalar >= LH_UNICODE_SURROGATE_HIGH && scalar <= LH_UNICODE_SURROGATE_END))
    {
        return 0;
    }
    lh_size_t count = 1u;
    lh_uint8_t prefix = 0;
    if (scalar >= LH_UNICODE_UTF16_SUPPLEMENTARY)
    {
        count = 4u;
        prefix = LH_UNICODE_UTF8_FOUR_MIN;
    }
    else if (scalar >= LH_UNICODE_UTF8_THREE_SCALAR)
    {
        count = 3u;
        prefix = LH_UNICODE_UTF8_THREE_MIN;
    }
    else if (scalar >= LH_UNICODE_UTF8_TWO_SCALAR)
    {
        count = 2u;
        prefix = LH_UNICODE_UTF8_TWO_TAG;
    }
    if (capacity < count)
    {
        return 0;
    }
    for (lh_size_t i = count - 1u; i; --i)
    {
        data[i] = (lh_uint8_t)(LH_UNICODE_UTF8_CONT_TAG | (scalar & LH_UNICODE_UTF8_CONT_PAYLOAD));
        scalar >>= LH_UNICODE_UTF8_CONT_BITS;
    }
    data[0] = (lh_uint8_t)(prefix | scalar);
    return count;
}
