/**
 * @file
 * @brief Synchronous logical block read callback.
 */
#ifndef CNOR_BLOCK_READ_H
#define CNOR_BLOCK_READ_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Read one validated contiguous block range.
 * @param[in,out] context Live serialized provider state.
 * @param[in] first First logical block index.
 * @param[in] count Number of complete blocks.
 * @param[out] data Writable buffer large enough for the validated range.
 * @return true on complete transfer; a failed transfer may modify the buffer.
 */
typedef cnor_bool_t (*cnor_block_read_fn_t)(void *context, cnor_uint64_t first, cnor_size_t count,
                                            cnor_uint8_t *data);

#endif /* CNOR_BLOCK_READ_H */
