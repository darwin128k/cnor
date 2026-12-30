/**
 * @file
 * @brief Unaligned integer encoding independent of the host byte order.
 */
#ifndef CNOR_BINARY_H
#define CNOR_BINARY_H
#include <stdint.h>

/**
 * @brief Decode an unaligned little-endian 16-bit integer.
 * @param[in] bytes Exactly 2 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
uint16_t
cnor_binary_read_le16(const uint8_t *bytes);

/**
 * @brief Encode a 16-bit integer in little-endian byte order.
 * @param[out] bytes Exactly 2 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
cnor_binary_write_le16(uint8_t *bytes, uint16_t value);

/**
 * @brief Decode an unaligned little-endian 32-bit integer.
 * @param[in] bytes Exactly 4 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
uint32_t
cnor_binary_read_le32(const uint8_t *bytes);

/**
 * @brief Encode a 32-bit integer in little-endian byte order.
 * @param[out] bytes Exactly 4 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
cnor_binary_write_le32(uint8_t *bytes, uint32_t value);

/**
 * @brief Decode an unaligned little-endian 64-bit integer.
 * @param[in] bytes Exactly 8 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
uint64_t
cnor_binary_read_le64(const uint8_t *bytes);

/**
 * @brief Encode a 64-bit integer in little-endian byte order.
 * @param[out] bytes Exactly 8 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
cnor_binary_write_le64(uint8_t *bytes, uint64_t value);

/**
 * @brief Decode an unaligned big-endian 16-bit integer.
 * @param[in] bytes Exactly 2 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
uint16_t
cnor_binary_read_be16(const uint8_t *bytes);

/**
 * @brief Encode a 16-bit integer in big-endian byte order.
 * @param[out] bytes Exactly 2 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
cnor_binary_write_be16(uint8_t *bytes, uint16_t value);

/**
 * @brief Decode an unaligned big-endian 32-bit integer.
 * @param[in] bytes Exactly 4 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
uint32_t
cnor_binary_read_be32(const uint8_t *bytes);

/**
 * @brief Encode a 32-bit integer in big-endian byte order.
 * @param[out] bytes Exactly 4 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
cnor_binary_write_be32(uint8_t *bytes, uint32_t value);

/**
 * @brief Decode an unaligned big-endian 64-bit integer.
 * @param[in] bytes Exactly 8 or more readable bytes; caller validates the extent.
 * @return Decoded unsigned value.
 */
uint64_t
cnor_binary_read_be64(const uint8_t *bytes);

/**
 * @brief Encode a 64-bit integer in big-endian byte order.
 * @param[out] bytes Exactly 8 or more writable bytes; caller validates the extent.
 * @param[in] value Unsigned value to encode.
 */
void
cnor_binary_write_be64(uint8_t *bytes, uint64_t value);

#endif
