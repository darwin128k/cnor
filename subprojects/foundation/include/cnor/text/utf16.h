/**
 * @file
 * @brief Bounded, strict UTF-16 scalar encoding and decoding.
 */
#ifndef CNOR_TEXT_UTF16_H
#define CNOR_TEXT_UTF16_H

#include "cnor/types/size.h"
#include "cnor/types/numeric.h"

/**
 * @brief Decode one complete Unicode scalar, including U+0000.
 * @param[in] data Readable code units, in native unit order; may be null.
 * @param[in] size Available code units.
 * @param[out] scalar Writable Unicode scalar, unchanged on failure.
 * @return Number of consumed code units, or zero for invalid or truncated input.
 *
 * Rejects surrogate scalars and malformed sequences. Does not scan for a terminator.
 */
cnor_size_t
cnor_text_utf16_decode(const cnor_uint16_t *data, cnor_size_t size, cnor_uint32_t *scalar);

/**
 * @brief Encode one valid Unicode scalar, including U+0000.
 * @param[in] scalar Unicode scalar to encode.
 * @param[out] data Writable code units, in native unit order; may be null.
 * @param[in] capacity Available code units.
 * @return Number of written code units, or zero on failure.
 *
 * Writes nothing on failure. Does not append a terminator or perform normalization.
 */
cnor_size_t
cnor_text_utf16_encode(cnor_uint32_t scalar, cnor_uint16_t *data, cnor_size_t capacity);

/**
 * @brief Transcode UTF-16 code units into UTF-8 bytes.
 * @param[in] units Readable code units, or null only for a zero count.
 * @param[in] count Number of code units.
 * @param[out] data Writable bytes, in native unit order.
 * @param[in] capacity Available bytes.
 * @return Number of written bytes, or zero for invalid input or insufficient room.
 *
 * The whole range is validated before any byte is written. The result has no
 * terminator and is not normalized.
 */
cnor_size_t
cnor_text_utf16_to_utf8(const cnor_uint16_t *units, cnor_size_t count, cnor_uint8_t *data,
                        cnor_size_t capacity);

#endif /* CNOR_TEXT_UTF16_H */
