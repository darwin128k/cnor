/**
 * @file
 * @brief Synchronous logical block read callback.
 */
#ifndef CNOR_BLOCK_READ_H
#define CNOR_BLOCK_READ_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Read one validated contiguous block range.
 * @param[in,out] context Live serialized provider state.
 * @param[in] first First logical block index.
 * @param[in] count Number of complete blocks.
 * @param[out] data Writable buffer large enough for the validated range.
 * @return true on complete transfer; a failed transfer may modify the buffer.
 */
typedef bool (*cnor_block_read_fn_t)(void *context, uint64_t first, size_t count, uint8_t *data);
#endif
