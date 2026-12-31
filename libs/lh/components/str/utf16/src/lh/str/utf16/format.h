/**
 * @file
 * @brief Unicode utf16 encoding limits.
 */
#ifndef LH_STR_UTF16_FORMAT_H
#define LH_STR_UTF16_FORMAT_H

/**
 * @brief Ten-bit surrogate payload mask.
 */
#ifndef LH_STR_UTF16_SURROGATE_MASK
#    define LH_STR_UTF16_SURROGATE_MASK 0x3ffu
#endif /* LH_STR_UTF16_SURROGATE_MASK */
/**
 * @brief Number of payload bits per surrogate.
 */
#ifndef LH_STR_UTF16_SURROGATE_BITS
#    define LH_STR_UTF16_SURROGATE_BITS 10u
#endif /* LH_STR_UTF16_SURROGATE_BITS */

#endif /* LH_STR_UTF16_FORMAT_H */
