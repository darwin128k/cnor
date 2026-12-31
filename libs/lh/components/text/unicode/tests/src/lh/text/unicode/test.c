/**
 * @file lh/text/unicode/test.c
 * @brief Verify that the Unicode scalar limits describe one consistent encoding space.
 */
#include "lh/text/unicode/scalar.h"

/**
 * @brief Check surrogate ranges and the scalars reachable through surrogate pairs.
 * @return Zero for success.
 */
int
main(void)
{
    unsigned long high = LH_UNICODE_SURROGATE_LOW - LH_UNICODE_SURROGATE_HIGH;
    unsigned long low = LH_UNICODE_SURROGATE_END - LH_UNICODE_SURROGATE_LOW + 1u;
    if (LH_UNICODE_SURROGATE_HIGH != 0xd800u || high != 1024u || low != 1024u)
    {
        return 1;
    }
    if (LH_UNICODE_UTF16_SUPPLEMENTARY != 0x10000u ||
        LH_UNICODE_MAX != LH_UNICODE_UTF16_SUPPLEMENTARY + high * low - 1u)
    {
        return 2;
    }
    return 0;
}
