/**
 * @file
 * @brief Unicode scalar encoding limits.
 */
#ifndef LH_STR_UNICODE_SCALAR_H
#define LH_STR_UNICODE_SCALAR_H

/**
 * @brief Minimum scalar requiring a surrogate pair.
 */
#ifndef LH_STR_UNICODE_UTF16_SUPPLEMENTARY
#    define LH_STR_UNICODE_UTF16_SUPPLEMENTARY 0x10000u
#endif /* LH_STR_UNICODE_UTF16_SUPPLEMENTARY */
/**
 * @brief Largest Unicode scalar.
 */
#ifndef LH_STR_UNICODE_MAX
#    define LH_STR_UNICODE_MAX 0x10ffffu
#endif /* LH_STR_UNICODE_MAX */
/**
 * @brief First high surrogate.
 */
#ifndef LH_STR_UNICODE_SURROGATE_HIGH
#    define LH_STR_UNICODE_SURROGATE_HIGH 0xd800u
#endif /* LH_STR_UNICODE_SURROGATE_HIGH */
/**
 * @brief First low surrogate.
 */
#ifndef LH_STR_UNICODE_SURROGATE_LOW
#    define LH_STR_UNICODE_SURROGATE_LOW 0xdc00u
#endif /* LH_STR_UNICODE_SURROGATE_LOW */
/**
 * @brief Last surrogate code unit.
 */
#ifndef LH_STR_UNICODE_SURROGATE_END
#    define LH_STR_UNICODE_SURROGATE_END 0xdfffu
#endif /* LH_STR_UNICODE_SURROGATE_END */

#endif /* LH_STR_UNICODE_SCALAR_H */
