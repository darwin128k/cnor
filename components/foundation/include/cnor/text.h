/**
 * @file
 * @brief Small freestanding text and bounded termination operations.
 */
#ifndef CNOR_TEXT_H
#define CNOR_TEXT_H

#include "cnor/types/boolean.h"
#include "cnor/types/size.h"

/**
 * @brief Compare two nonempty terminated strings exactly.
 * @param[in] left Readable terminated string, possibly null.
 * @param[in] right Readable terminated string, possibly null.
 * @return true only when both strings are nonempty and identical.
 */
cnor_bool_t
cnor_text_equal(const char *left, const char *right);
/**
 * @brief Find the first NUL in a bounded byte string.
 * @param[in] data Readable storage of at least capacity bytes, or null.
 * @param[in] capacity Maximum accessible byte count.
 * @return Byte count including NUL, or zero when absent or data is null.
 */
cnor_size_t
cnor_text_terminated(const void *data, cnor_size_t capacity);

#endif /* CNOR_TEXT_H */
