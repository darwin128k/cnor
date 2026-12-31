/**
 * @file
 * @brief Unaligned integer encoding independent of the host byte order.
 */
#ifndef LH_BIT_ENDIAN_H
#define LH_BIT_ENDIAN_H

#include "lh/numeric/fixed/types.h"

/**
 * @brief Decode an unaligned little-endian 16-bit integer.
 * @param[in] bytes Exactly 2 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
lh_uint16_t
lh_bit_endian_read_le16(const lh_uint8_t *bytes);

/**
 * @brief Encode a 16-bit integer in little-endian byte order.
 * @param[out] bytes Exactly 2 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
lh_bit_endian_write_le16(lh_uint8_t *bytes, lh_uint16_t value);

/**
 * @brief Decode an unaligned little-endian 32-bit integer.
 * @param[in] bytes Exactly 4 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
lh_uint32_t
lh_bit_endian_read_le32(const lh_uint8_t *bytes);

/**
 * @brief Encode a 32-bit integer in little-endian byte order.
 * @param[out] bytes Exactly 4 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
lh_bit_endian_write_le32(lh_uint8_t *bytes, lh_uint32_t value);

/**
 * @brief Decode an unaligned little-endian 64-bit integer.
 * @param[in] bytes Exactly 8 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
lh_uint64_t
lh_bit_endian_read_le64(const lh_uint8_t *bytes);

/**
 * @brief Encode a 64-bit integer in little-endian byte order.
 * @param[out] bytes Exactly 8 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
lh_bit_endian_write_le64(lh_uint8_t *bytes, lh_uint64_t value);

/**
 * @brief Decode an unaligned big-endian 16-bit integer.
 * @param[in] bytes Exactly 2 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
lh_uint16_t
lh_bit_endian_read_be16(const lh_uint8_t *bytes);

/**
 * @brief Encode a 16-bit integer in big-endian byte order.
 * @param[out] bytes Exactly 2 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
lh_bit_endian_write_be16(lh_uint8_t *bytes, lh_uint16_t value);

/**
 * @brief Decode an unaligned big-endian 32-bit integer.
 * @param[in] bytes Exactly 4 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
lh_uint32_t
lh_bit_endian_read_be32(const lh_uint8_t *bytes);

/**
 * @brief Encode a 32-bit integer in big-endian byte order.
 * @param[out] bytes Exactly 4 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
lh_bit_endian_write_be32(lh_uint8_t *bytes, lh_uint32_t value);

/**
 * @brief Decode an unaligned big-endian 64-bit integer.
 * @param[in] bytes Exactly 8 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
lh_uint64_t
lh_bit_endian_read_be64(const lh_uint8_t *bytes);

/**
 * @brief Encode a 64-bit integer in big-endian byte order.
 * @param[out] bytes Exactly 8 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
lh_bit_endian_write_be64(lh_uint8_t *bytes, lh_uint64_t value);

#endif /* LH_BIT_ENDIAN_H */
