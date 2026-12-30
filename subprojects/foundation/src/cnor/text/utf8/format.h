/**
 * @file
 * @brief Unicode utf8 encoding limits.
 */
#ifndef CNOR_TEXT_UTF8_FORMAT_H
#define CNOR_TEXT_UTF8_FORMAT_H
/**
 * @brief Largest ASCII byte.
 */
#ifndef CNOR_UNICODE_ASCII_MAX
#    define CNOR_UNICODE_ASCII_MAX 0x7fu
#endif
/**
 * @brief Prefix used to encode a two-byte UTF-8 sequence.
 */
#ifndef CNOR_UNICODE_UTF8_TWO_TAG
#    define CNOR_UNICODE_UTF8_TWO_TAG 0xc0u
#endif
/**
 * @brief Minimum valid two-byte UTF-8 lead.
 */
#ifndef CNOR_UNICODE_UTF8_TWO_MIN
#    define CNOR_UNICODE_UTF8_TWO_MIN 0xc2u
#endif
/**
 * @brief Maximum two-byte UTF-8 lead.
 */
#ifndef CNOR_UNICODE_UTF8_TWO_MAX
#    define CNOR_UNICODE_UTF8_TWO_MAX 0xdfu
#endif
/**
 * @brief Minimum three-byte UTF-8 lead.
 */
#ifndef CNOR_UNICODE_UTF8_THREE_MIN
#    define CNOR_UNICODE_UTF8_THREE_MIN 0xe0u
#endif
/**
 * @brief Maximum three-byte UTF-8 lead.
 */
#ifndef CNOR_UNICODE_UTF8_THREE_MAX
#    define CNOR_UNICODE_UTF8_THREE_MAX 0xefu
#endif
/**
 * @brief Minimum four-byte UTF-8 lead.
 */
#ifndef CNOR_UNICODE_UTF8_FOUR_MIN
#    define CNOR_UNICODE_UTF8_FOUR_MIN 0xf0u
#endif
/**
 * @brief Maximum four-byte UTF-8 lead.
 */
#ifndef CNOR_UNICODE_UTF8_FOUR_MAX
#    define CNOR_UNICODE_UTF8_FOUR_MAX 0xf4u
#endif
/**
 * @brief Two-byte sequence lead payload mask.
 */
#ifndef CNOR_UNICODE_UTF8_TWO_MASK
#    define CNOR_UNICODE_UTF8_TWO_MASK 0x1fu
#endif
/**
 * @brief Three-byte sequence lead payload mask.
 */
#ifndef CNOR_UNICODE_UTF8_THREE_MASK
#    define CNOR_UNICODE_UTF8_THREE_MASK 0x0fu
#endif
/**
 * @brief Four-byte sequence lead payload mask.
 */
#ifndef CNOR_UNICODE_UTF8_FOUR_MASK
#    define CNOR_UNICODE_UTF8_FOUR_MASK 0x07u
#endif
/**
 * @brief UTF-8 continuation prefix mask.
 */
#ifndef CNOR_UNICODE_UTF8_CONT_MASK
#    define CNOR_UNICODE_UTF8_CONT_MASK 0xc0u
#endif
/**
 * @brief UTF-8 continuation prefix.
 */
#ifndef CNOR_UNICODE_UTF8_CONT_TAG
#    define CNOR_UNICODE_UTF8_CONT_TAG 0x80u
#endif
/**
 * @brief UTF-8 continuation payload mask.
 */
#ifndef CNOR_UNICODE_UTF8_CONT_PAYLOAD
#    define CNOR_UNICODE_UTF8_CONT_PAYLOAD 0x3fu
#endif
/**
 * @brief Payload bits in a UTF-8 continuation byte.
 */
#ifndef CNOR_UNICODE_UTF8_CONT_BITS
#    define CNOR_UNICODE_UTF8_CONT_BITS 6u
#endif
/**
 * @brief Minimum scalar requiring two UTF-8 bytes.
 */
#ifndef CNOR_UNICODE_UTF8_TWO_SCALAR
#    define CNOR_UNICODE_UTF8_TWO_SCALAR 0x80u
#endif
/**
 * @brief Minimum scalar requiring three UTF-8 bytes.
 */
#ifndef CNOR_UNICODE_UTF8_THREE_SCALAR
#    define CNOR_UNICODE_UTF8_THREE_SCALAR 0x800u
#endif
#endif
