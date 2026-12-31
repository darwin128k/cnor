/**
 * @file
 * @brief Bounded borrowed views of ordinary byte buffers.
 */
#ifndef LH_MEMORY_VIEW_H
#define LH_MEMORY_VIEW_H

#include "lh/size/types.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Borrow a readable subrange without overflowing its endpoint.
 * @param[in] data Readable storage of at least extent bytes, or null.
 * @param[in] extent Actual accessible byte count.
 * @param[in] offset First requested byte.
 * @param[in] size Requested byte count.
 * @return Borrowed pointer to the subrange, or null for invalid input.
 *
 * An empty range at the end returns a one-past pointer that must not be dereferenced.
 * The caller owns storage and its lifetime; this does not validate arbitrary addresses.
 */
const lh_uint8_t *
lh_memory_view_read(const void *data, lh_size_t extent, lh_size_t offset, lh_size_t size);

/**
 * @brief Borrow a writable subrange without overflowing its endpoint.
 * @param[in,out] data Writable storage of at least extent bytes, or null.
 * @param[in] extent Actual accessible byte count.
 * @param[in] offset First requested byte.
 * @param[in] size Requested byte count.
 * @return Borrowed pointer to the subrange, or null for invalid input.
 *
 * An empty range at the end returns a one-past pointer.
 * This does not grant ownership or change the storage lifetime.
 */
lh_uint8_t *
lh_memory_view_write(void *data, lh_size_t extent, lh_size_t offset, lh_size_t size);

#endif /* LH_MEMORY_VIEW_H */
