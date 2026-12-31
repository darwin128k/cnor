/**
 * @file
 * @brief Unicode utf8 encoding limits.
 */
#ifndef LH_TEXT_UTF8_FORMAT_H
#define LH_TEXT_UTF8_FORMAT_H

/**
 * @brief Largest ASCII byte.
 */
#ifndef LH_UNICODE_ASCII_MAX
#    define LH_UNICODE_ASCII_MAX 0x7fu

#endif /* LH_UNICODE_ASCII_MAX */
/**
 * @brief Prefix used to encode a two-byte UTF-8 sequence.
 */
#ifndef LH_UNICODE_UTF8_TWO_TAG
#    define LH_UNICODE_UTF8_TWO_TAG 0xc0u

#endif /* LH_UNICODE_UTF8_TWO_TAG */
/**
 * @brief Minimum valid two-byte UTF-8 lead.
 */
#ifndef LH_UNICODE_UTF8_TWO_MIN
#    define LH_UNICODE_UTF8_TWO_MIN 0xc2u

#endif /* LH_UNICODE_UTF8_TWO_MIN */
/**
 * @brief Maximum two-byte UTF-8 lead.
 */
#ifndef LH_UNICODE_UTF8_TWO_MAX
#    define LH_UNICODE_UTF8_TWO_MAX 0xdfu

#endif /* LH_UNICODE_UTF8_TWO_MAX */
/**
 * @brief Minimum three-byte UTF-8 lead.
 */
#ifndef LH_UNICODE_UTF8_THREE_MIN
#    define LH_UNICODE_UTF8_THREE_MIN 0xe0u

#endif /* LH_UNICODE_UTF8_THREE_MIN */
/**
 * @brief Maximum three-byte UTF-8 lead.
 */
#ifndef LH_UNICODE_UTF8_THREE_MAX
#    define LH_UNICODE_UTF8_THREE_MAX 0xefu

#endif /* LH_UNICODE_UTF8_THREE_MAX */
/**
 * @brief Minimum four-byte UTF-8 lead.
 */
#ifndef LH_UNICODE_UTF8_FOUR_MIN
#    define LH_UNICODE_UTF8_FOUR_MIN 0xf0u

#endif /* LH_UNICODE_UTF8_FOUR_MIN */
/**
 * @brief Maximum four-byte UTF-8 lead.
 */
#ifndef LH_UNICODE_UTF8_FOUR_MAX
#    define LH_UNICODE_UTF8_FOUR_MAX 0xf4u

#endif /* LH_UNICODE_UTF8_FOUR_MAX */
/**
 * @brief Two-byte sequence lead payload mask.
 */
#ifndef LH_UNICODE_UTF8_TWO_MASK
#    define LH_UNICODE_UTF8_TWO_MASK 0x1fu

#endif /* LH_UNICODE_UTF8_TWO_MASK */
/**
 * @brief Three-byte sequence lead payload mask.
 */
#ifndef LH_UNICODE_UTF8_THREE_MASK
#    define LH_UNICODE_UTF8_THREE_MASK 0x0fu

#endif /* LH_UNICODE_UTF8_THREE_MASK */
/**
 * @brief Four-byte sequence lead payload mask.
 */
#ifndef LH_UNICODE_UTF8_FOUR_MASK
#    define LH_UNICODE_UTF8_FOUR_MASK 0x07u

#endif /* LH_UNICODE_UTF8_FOUR_MASK */
/**
 * @brief UTF-8 continuation prefix mask.
 */
#ifndef LH_UNICODE_UTF8_CONT_MASK
#    define LH_UNICODE_UTF8_CONT_MASK 0xc0u

#endif /* LH_UNICODE_UTF8_CONT_MASK */
/**
 * @brief UTF-8 continuation prefix.
 */
#ifndef LH_UNICODE_UTF8_CONT_TAG
#    define LH_UNICODE_UTF8_CONT_TAG 0x80u

#endif /* LH_UNICODE_UTF8_CONT_TAG */
/**
 * @brief UTF-8 continuation payload mask.
 */
#ifndef LH_UNICODE_UTF8_CONT_PAYLOAD
#    define LH_UNICODE_UTF8_CONT_PAYLOAD 0x3fu

#endif /* LH_UNICODE_UTF8_CONT_PAYLOAD */
/**
 * @brief Payload bits in a UTF-8 continuation byte.
 */
#ifndef LH_UNICODE_UTF8_CONT_BITS
#    define LH_UNICODE_UTF8_CONT_BITS 6u

#endif /* LH_UNICODE_UTF8_CONT_BITS */
/**
 * @brief Minimum scalar requiring two UTF-8 bytes.
 */
#ifndef LH_UNICODE_UTF8_TWO_SCALAR
#    define LH_UNICODE_UTF8_TWO_SCALAR 0x80u

#endif /* LH_UNICODE_UTF8_TWO_SCALAR */
/**
 * @brief Minimum scalar requiring three UTF-8 bytes.
 */
#ifndef LH_UNICODE_UTF8_THREE_SCALAR
#    define LH_UNICODE_UTF8_THREE_SCALAR 0x800u

#endif /* LH_UNICODE_UTF8_THREE_SCALAR */

#endif /* LH_TEXT_UTF8_FORMAT_H */
