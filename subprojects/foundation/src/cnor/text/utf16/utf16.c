/**
 * @file
 * @brief Native-order UTF-16 code unit conversion without allocation.
 */
#include "cnor/text/utf16.h"
#include "cnor/text/unicode/scalar.h"
#include "format.h"

cnor_size_t
cnor_text_utf16_decode(const cnor_uint16_t *data, cnor_size_t size, cnor_uint32_t *scalar)
{
    if (!data || !size || !scalar)
    {
        return 0;
    }
    cnor_uint32_t value = data[0];
    if (value >= CNOR_UNICODE_SURROGATE_LOW && value <= CNOR_UNICODE_SURROGATE_END)
    {
        return 0;
    }
    if (value >= CNOR_UNICODE_SURROGATE_HIGH && value < CNOR_UNICODE_SURROGATE_LOW)
    {
        if (size < 2u || data[1] < CNOR_UNICODE_SURROGATE_LOW ||
            data[1] > CNOR_UNICODE_SURROGATE_END)
        {
            return 0;
        }
        *scalar = CNOR_UNICODE_UTF16_SUPPLEMENTARY +
                  ((value - CNOR_UNICODE_SURROGATE_HIGH) << CNOR_UNICODE_SURROGATE_BITS) +
                  (data[1] - CNOR_UNICODE_SURROGATE_LOW);
        return 2u;
    }
    *scalar = value;
    return 1u;
}

cnor_size_t
cnor_text_utf16_encode(cnor_uint32_t scalar, cnor_uint16_t *data, cnor_size_t capacity)
{
    if (!data || !capacity || scalar > CNOR_UNICODE_MAX ||
        (scalar >= CNOR_UNICODE_SURROGATE_HIGH && scalar <= CNOR_UNICODE_SURROGATE_END))
    {
        return 0;
    }
    if (scalar < CNOR_UNICODE_UTF16_SUPPLEMENTARY)
    {
        data[0] = (cnor_uint16_t)scalar;
        return 1u;
    }
    if (capacity < 2u)
    {
        return 0;
    }
    scalar -= CNOR_UNICODE_UTF16_SUPPLEMENTARY;
    data[0] =
        (cnor_uint16_t)(CNOR_UNICODE_SURROGATE_HIGH + (scalar >> CNOR_UNICODE_SURROGATE_BITS));
    data[1] = (cnor_uint16_t)(CNOR_UNICODE_SURROGATE_LOW + (scalar & CNOR_UNICODE_SURROGATE_MASK));
    return 2u;
}
