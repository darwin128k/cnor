/**
 * @file
 * @brief Unicode scalar encoding limits.
 */
#ifndef CNOR_TEXT_SCALAR_FORMAT_H
#define CNOR_TEXT_SCALAR_FORMAT_H

/**
 * @brief Minimum scalar requiring a surrogate pair.
 */
#ifndef CNOR_UNICODE_UTF16_SUPPLEMENTARY
#    define CNOR_UNICODE_UTF16_SUPPLEMENTARY 0x10000u

#endif /* CNOR_UNICODE_UTF16_SUPPLEMENTARY */
/**
 * @brief Largest Unicode scalar.
 */
#ifndef CNOR_UNICODE_MAX
#    define CNOR_UNICODE_MAX 0x10ffffu

#endif /* CNOR_UNICODE_MAX */
/**
 * @brief First high surrogate.
 */
#ifndef CNOR_UNICODE_SURROGATE_HIGH
#    define CNOR_UNICODE_SURROGATE_HIGH 0xd800u

#endif /* CNOR_UNICODE_SURROGATE_HIGH */
/**
 * @brief First low surrogate.
 */
#ifndef CNOR_UNICODE_SURROGATE_LOW
#    define CNOR_UNICODE_SURROGATE_LOW 0xdc00u

#endif /* CNOR_UNICODE_SURROGATE_LOW */
/**
 * @brief Last surrogate code unit.
 */
#ifndef CNOR_UNICODE_SURROGATE_END
#    define CNOR_UNICODE_SURROGATE_END 0xdfffu

#endif /* CNOR_UNICODE_SURROGATE_END */

#endif /* CNOR_TEXT_SCALAR_FORMAT_H */
