/**
 * @file
 * @brief Native-order UTF-16 code unit conversion without allocation.
 */
#include "cnor/text/utf16.h"
#include "cnor/text/unicode/scalar.h"
#include "format.h"

size_t
cnor_text_utf16_decode(const uint16_t *data, size_t size, uint32_t *scalar)
{
    if (!data || !size || !scalar)
    {
        return 0;
    }
    uint32_t value = data[0];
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

size_t
cnor_text_utf16_encode(uint32_t scalar, uint16_t *data, size_t capacity)
{
    if (!data || !capacity || scalar > CNOR_UNICODE_MAX ||
        (scalar >= CNOR_UNICODE_SURROGATE_HIGH && scalar <= CNOR_UNICODE_SURROGATE_END))
    {
        return 0;
    }
    if (scalar < CNOR_UNICODE_UTF16_SUPPLEMENTARY)
    {
        data[0] = (uint16_t)scalar;
        return 1u;
    }
    if (capacity < 2u)
    {
        return 0;
    }
    scalar -= CNOR_UNICODE_UTF16_SUPPLEMENTARY;
    data[0] = (uint16_t)(CNOR_UNICODE_SURROGATE_HIGH + (scalar >> CNOR_UNICODE_SURROGATE_BITS));
    data[1] = (uint16_t)(CNOR_UNICODE_SURROGATE_LOW + (scalar & CNOR_UNICODE_SURROGATE_MASK));
    return 2u;
}
