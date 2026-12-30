/**
 * @file
 * @brief Unicode utf16 encoding limits.
 */
#ifndef CNOR_TEXT_UTF16_FORMAT_H
#define CNOR_TEXT_UTF16_FORMAT_H

/**
 * @brief Ten-bit surrogate payload mask.
 */
#ifndef CNOR_UNICODE_SURROGATE_MASK
#    define CNOR_UNICODE_SURROGATE_MASK 0x3ffu

#endif /* CNOR_UNICODE_SURROGATE_MASK */
/**
 * @brief Number of payload bits per surrogate.
 */
#ifndef CNOR_UNICODE_SURROGATE_BITS
#    define CNOR_UNICODE_SURROGATE_BITS 10u

#endif /* CNOR_UNICODE_SURROGATE_BITS */

#endif /* CNOR_TEXT_UTF16_FORMAT_H */
