/**
 * @file
 * @brief Unicode utf16 encoding limits.
 */
#ifndef LH_TEXT_UTF16_FORMAT_H
#define LH_TEXT_UTF16_FORMAT_H

/**
 * @brief Ten-bit surrogate payload mask.
 */
#ifndef LH_UNICODE_SURROGATE_MASK
#    define LH_UNICODE_SURROGATE_MASK 0x3ffu

#endif /* LH_UNICODE_SURROGATE_MASK */
/**
 * @brief Number of payload bits per surrogate.
 */
#ifndef LH_UNICODE_SURROGATE_BITS
#    define LH_UNICODE_SURROGATE_BITS 10u

#endif /* LH_UNICODE_SURROGATE_BITS */

#endif /* LH_TEXT_UTF16_FORMAT_H */
