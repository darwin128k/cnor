/**
 * @file
 * @brief Bounded borrowed views of ordinary byte buffers.
 */
#ifndef CNOR_MEMORY_VIEW_H
#define CNOR_MEMORY_VIEW_H

#include "cnor/types/size.h"
#include "cnor/types/numeric.h"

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
const cnor_uint8_t *
cnor_memory_view_read(const void *data, cnor_size_t extent, cnor_size_t offset, cnor_size_t size);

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
cnor_uint8_t *
cnor_memory_view_write(void *data, cnor_size_t extent, cnor_size_t offset, cnor_size_t size);

#endif /* CNOR_MEMORY_VIEW_H */
