/**
 * @file
 * @brief Freestanding operations on caller-owned ordinary memory.
 */
#ifndef LH_MEMORY_BYTES_H
#define LH_MEMORY_BYTES_H

#include "lh/types/boolean.h"
#include "lh/size/types.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Copy bytes between disjoint ordinary memory ranges.
 * @param[out] destination Writable storage of at least size bytes.
 * @param[in] source Readable storage of at least size bytes.
 * @param[in] size Byte count; both pointers may be null only for zero.
 *
 * The caller validates both ranges and guarantees no overlap.
 * Not a volatile device-access operation.
 */
void
lh_memory_bytes_copy(void *destination, const void *source, lh_size_t size);

/**
 * @brief Fill ordinary memory with one byte value.
 * @param[out] data Writable storage of at least size bytes.
 * @param[in] value Repeated byte value.
 * @param[in] size Byte count; data may be null only for zero.
 *
 * This is not a secure erasure or volatile device-access operation.
 */
void
lh_memory_bytes_fill(void *data, lh_uint8_t value, lh_size_t size);

/**
 * @brief Check whether an ordinary byte range contains only zero.
 * @param[in] data Readable storage of at least size bytes, or null.
 * @param[in] size Byte count.
 * @return true for an empty or all-zero range, false for a nonempty null range.
 *
 * This is not a constant-time cryptographic comparison.
 */
lh_bool_t
lh_memory_bytes_is_zero(const void *data, lh_size_t size);

/**
 * @brief Compare two ordinary byte ranges for exact equality.
 * @param[in] left Readable storage of at least size bytes, or null.
 * @param[in] right Readable storage of at least size bytes, or null.
 * @param[in] size Byte count to compare.
 * @return true when both ranges hold identical bytes.
 *
 * Two empty ranges are equal. A nonempty range with a null pointer is never
 * equal to any range. This is not a constant-time cryptographic comparison.
 */
lh_bool_t
lh_memory_bytes_equal(const void *left, const void *right, lh_size_t size);

#endif /* LH_MEMORY_BYTES_H */
