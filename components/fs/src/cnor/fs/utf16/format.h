/**
 * @file
 * @brief Unicode scalar and UTF-16 encoding limits.
 */
#ifndef CNOR_FS_UTF16_FORMAT_H
#define CNOR_FS_UTF16_FORMAT_H

/**
 * @brief Ten-bit surrogate payload mask.
 */
#ifndef CNOR_FS_UTF16_SURROGATE_MASK
#    define CNOR_FS_UTF16_SURROGATE_MASK 0x3ffu
#endif /* CNOR_FS_UTF16_SURROGATE_MASK */
/**
 * @brief Number of payload bits per surrogate.
 */
#ifndef CNOR_FS_UTF16_SURROGATE_BITS
#    define CNOR_FS_UTF16_SURROGATE_BITS 10u
#endif /* CNOR_FS_UTF16_SURROGATE_BITS */
/**
 * @brief Minimum scalar requiring a surrogate pair.
 */
#ifndef CNOR_FS_UTF16_SUPPLEMENTARY
#    define CNOR_FS_UTF16_SUPPLEMENTARY 0x10000u
#endif /* CNOR_FS_UTF16_SUPPLEMENTARY */
/**
 * @brief Largest Unicode scalar.
 */
#ifndef CNOR_FS_UTF16_SCALAR_MAX
#    define CNOR_FS_UTF16_SCALAR_MAX 0x10ffffu
#endif /* CNOR_FS_UTF16_SCALAR_MAX */
/**
 * @brief First high surrogate.
 */
#ifndef CNOR_FS_UTF16_SURROGATE_HIGH
#    define CNOR_FS_UTF16_SURROGATE_HIGH 0xd800u
#endif /* CNOR_FS_UTF16_SURROGATE_HIGH */
/**
 * @brief First low surrogate.
 */
#ifndef CNOR_FS_UTF16_SURROGATE_LOW
#    define CNOR_FS_UTF16_SURROGATE_LOW 0xdc00u
#endif /* CNOR_FS_UTF16_SURROGATE_LOW */
/**
 * @brief Last surrogate code unit.
 */
#ifndef CNOR_FS_UTF16_SURROGATE_END
#    define CNOR_FS_UTF16_SURROGATE_END 0xdfffu
#endif /* CNOR_FS_UTF16_SURROGATE_END */
/**
 * @brief Largest UTF-8 sequence of one scalar in bytes.
 */
#ifndef CNOR_FS_UTF16_UTF8_BYTES
#    define CNOR_FS_UTF16_UTF8_BYTES 4u
#endif /* CNOR_FS_UTF16_UTF8_BYTES */

#endif /* CNOR_FS_UTF16_FORMAT_H */
