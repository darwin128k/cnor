/**
 * @file
 * @brief Small freestanding text and bounded termination operations.
 */
#ifndef CNOR_STR_H
#define CNOR_STR_H

#include "lh/core/bool.h"
#include "lh/core/size.h"

/**
 * @brief Compare two nonempty terminated strings exactly.
 * @param[in] left Readable terminated string, possibly null.
 * @param[in] right Readable terminated string, possibly null.
 * @return true only when both strings are nonempty and identical.
 */
lh_bool_t
cnor_str_equal(const char *left, const char *right);
/**
 * @brief Find the first NUL in a bounded byte string.
 * @param[in] data Readable storage of at least capacity bytes, or null.
 * @param[in] capacity Maximum accessible byte count.
 * @return Byte count including NUL, or zero when absent or data is null.
 */
lh_usize_t
cnor_str_terminated(const void *data, lh_usize_t capacity);

#endif /* CNOR_STR_H */
