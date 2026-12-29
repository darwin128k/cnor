/**
 * @file
 * @brief Synchronous logical block write callback.
 */
#ifndef CNOR_BLOCK_WRITE_H
#define CNOR_BLOCK_WRITE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Write one validated contiguous block range.
 * @param[in,out] context Live serialized provider state.
 * @param[in] first First logical block index.
 * @param[in] count Number of complete blocks.
 * @param[in] data Readable source bytes for the validated range.
 * @return true on complete transfer; a failed transfer may modify storage.
 */
typedef bool (*cnor_block_write_fn_t)(void *context, uint64_t first, size_t count,
                                      const uint8_t *data);
#endif
