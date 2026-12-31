/**
 * @file
 * @brief Bounded, strict UTF-8 scalar encoding and decoding.
 */
#ifndef CNOR_TEXT_UTF8_H
#define CNOR_TEXT_UTF8_H

#include "cnor/types/size.h"
#include "cnor/types/numeric.h"

/**
 * @brief Maximum bytes in one encoded Unicode scalar.
 */
#ifndef CNOR_TEXT_UTF8_MAX_BYTES
#    define CNOR_TEXT_UTF8_MAX_BYTES 4u

#endif /* CNOR_TEXT_UTF8_MAX_BYTES */

/**
 * @brief Decode one complete Unicode scalar, including U+0000.
 * @param[in] data Readable bytes, in native unit order; may be null.
 * @param[in] size Available bytes.
 * @param[out] scalar Writable Unicode scalar, unchanged on failure.
 * @return Number of consumed bytes, or zero for invalid or truncated input.
 *
 * Rejects surrogate scalars and malformed sequences. Does not scan for a terminator.
 */
cnor_size_t
cnor_text_utf8_decode(const cnor_uint8_t *data, cnor_size_t size, cnor_uint32_t *scalar);

/**
 * @brief Encode one valid Unicode scalar, including U+0000.
 * @param[in] scalar Unicode scalar to encode.
 * @param[out] data Writable bytes, in native unit order; may be null.
 * @param[in] capacity Available bytes.
 * @return Number of written bytes, or zero on failure.
 *
 * Writes nothing on failure. Does not append a terminator or perform normalization.
 */
cnor_size_t
cnor_text_utf8_encode(cnor_uint32_t scalar, cnor_uint8_t *data, cnor_size_t capacity);

#endif /* CNOR_TEXT_UTF8_H */
