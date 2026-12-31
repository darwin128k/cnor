/**
 * @file
 * @brief Unicode scalar encoding limits.
 */
#ifndef LH_TEXT_SCALAR_FORMAT_H
#define LH_TEXT_SCALAR_FORMAT_H

/**
 * @brief Minimum scalar requiring a surrogate pair.
 */
#ifndef LH_UNICODE_UTF16_SUPPLEMENTARY
#    define LH_UNICODE_UTF16_SUPPLEMENTARY 0x10000u

#endif /* LH_UNICODE_UTF16_SUPPLEMENTARY */
/**
 * @brief Largest Unicode scalar.
 */
#ifndef LH_UNICODE_MAX
#    define LH_UNICODE_MAX 0x10ffffu

#endif /* LH_UNICODE_MAX */
/**
 * @brief First high surrogate.
 */
#ifndef LH_UNICODE_SURROGATE_HIGH
#    define LH_UNICODE_SURROGATE_HIGH 0xd800u

#endif /* LH_UNICODE_SURROGATE_HIGH */
/**
 * @brief First low surrogate.
 */
#ifndef LH_UNICODE_SURROGATE_LOW
#    define LH_UNICODE_SURROGATE_LOW 0xdc00u

#endif /* LH_UNICODE_SURROGATE_LOW */
/**
 * @brief Last surrogate code unit.
 */
#ifndef LH_UNICODE_SURROGATE_END
#    define LH_UNICODE_SURROGATE_END 0xdfffu

#endif /* LH_UNICODE_SURROGATE_END */

#endif /* LH_TEXT_SCALAR_FORMAT_H */
