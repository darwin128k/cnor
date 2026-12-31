/**
 * @file
 * @brief Checks of byte ranges.
 */
#ifndef CNOR_BYTES_H
#define CNOR_BYTES_H

#include "lh/core/bool.h"
#include "lh/core/size.h"

/**
 * @brief Test whether a byte range contains only zeros.
 * @param[in] data Readable range, or null for an empty one.
 * @param[in] size Range extent in bytes.
 * @return true for an empty or all-zero range, false for a null nonempty one.
 */
lh_bool_t
cnor_bytes_is_zero(const void *data, lh_usize_t size);

#endif /* CNOR_BYTES_H */
