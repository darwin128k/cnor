/**
 * @file
 * @brief Strict shortest-form UTF-8 conversion with explicit extents.
 */
#include "cnor/text/utf8.h"
#include "cnor/text/unicode/scalar.h"
#include "format.h"

cnor_size_t
cnor_text_utf8_decode(const cnor_uint8_t *data, cnor_size_t size, cnor_uint32_t *scalar)
{
    if (!data || !size || !scalar)
    {
        return 0;
    }
    cnor_uint32_t value = data[0];
    cnor_uint32_t minimum = 0;
    cnor_size_t count = 1u;
    if (value <= CNOR_UNICODE_ASCII_MAX)
    {
        count = 1u;
    }
    else if (value >= CNOR_UNICODE_UTF8_TWO_MIN && value <= CNOR_UNICODE_UTF8_TWO_MAX)
    {
        value &= CNOR_UNICODE_UTF8_TWO_MASK;
        count = 2u;
        minimum = CNOR_UNICODE_UTF8_TWO_SCALAR;
    }
    else if (value >= CNOR_UNICODE_UTF8_THREE_MIN && value <= CNOR_UNICODE_UTF8_THREE_MAX)
    {
        value &= CNOR_UNICODE_UTF8_THREE_MASK;
        count = 3u;
        minimum = CNOR_UNICODE_UTF8_THREE_SCALAR;
    }
    else if (value >= CNOR_UNICODE_UTF8_FOUR_MIN && value <= CNOR_UNICODE_UTF8_FOUR_MAX)
    {
        value &= CNOR_UNICODE_UTF8_FOUR_MASK;
        count = 4u;
        minimum = CNOR_UNICODE_UTF16_SUPPLEMENTARY;
    }
    else
    {
        return 0;
    }
    if (count > size)
    {
        return 0;
    }
    for (cnor_size_t i = 1u; i < count; ++i)
    {
        cnor_uint8_t byte = data[i];
        if ((byte & CNOR_UNICODE_UTF8_CONT_MASK) != CNOR_UNICODE_UTF8_CONT_TAG)
        {
            return 0;
        }
        value = (value << CNOR_UNICODE_UTF8_CONT_BITS) | (byte & CNOR_UNICODE_UTF8_CONT_PAYLOAD);
    }
    if (value < minimum || value > CNOR_UNICODE_MAX ||
        (value >= CNOR_UNICODE_SURROGATE_HIGH && value <= CNOR_UNICODE_SURROGATE_END))
    {
        return 0;
    }
    *scalar = value;
    return count;
}

cnor_size_t
cnor_text_utf8_encode(cnor_uint32_t scalar, cnor_uint8_t *data, cnor_size_t capacity)
{
    if (!data || scalar > CNOR_UNICODE_MAX ||
        (scalar >= CNOR_UNICODE_SURROGATE_HIGH && scalar <= CNOR_UNICODE_SURROGATE_END))
    {
        return 0;
    }
    cnor_size_t count = 1u;
    cnor_uint8_t prefix = 0;
    if (scalar >= CNOR_UNICODE_UTF16_SUPPLEMENTARY)
    {
        count = 4u;
        prefix = CNOR_UNICODE_UTF8_FOUR_MIN;
    }
    else if (scalar >= CNOR_UNICODE_UTF8_THREE_SCALAR)
    {
        count = 3u;
        prefix = CNOR_UNICODE_UTF8_THREE_MIN;
    }
    else if (scalar >= CNOR_UNICODE_UTF8_TWO_SCALAR)
    {
        count = 2u;
        prefix = CNOR_UNICODE_UTF8_TWO_TAG;
    }
    if (capacity < count)
    {
        return 0;
    }
    for (cnor_size_t i = count - 1u; i; --i)
    {
        data[i] =
            (cnor_uint8_t)(CNOR_UNICODE_UTF8_CONT_TAG | (scalar & CNOR_UNICODE_UTF8_CONT_PAYLOAD));
        scalar >>= CNOR_UNICODE_UTF8_CONT_BITS;
    }
    data[0] = (cnor_uint8_t)(prefix | scalar);
    return count;
}
