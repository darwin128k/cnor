/**
 * @file
 * @brief Small freestanding text and bounded termination operations.
 */
#ifndef LH_TEXT_H
#define LH_TEXT_H

#include "lh/types/boolean.h"
#include "lh/types/size.h"

/**
 * @brief Compare two nonempty terminated strings exactly.
 * @param[in] left Readable terminated string, possibly null.
 * @param[in] right Readable terminated string, possibly null.
 * @return true only when both strings are nonempty and identical.
 */
lh_bool_t
lh_text_equal(const char *left, const char *right);
/**
 * @brief Find the first NUL in a bounded byte string.
 * @param[in] data Readable storage of at least capacity bytes, or null.
 * @param[in] capacity Maximum accessible byte count.
 * @return Byte count including NUL, or zero when absent or data is null.
 */
lh_size_t
lh_text_terminated(const void *data, lh_size_t capacity);

#endif /* LH_TEXT_H */
