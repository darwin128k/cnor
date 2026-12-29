/**
 * @file
 * @brief Explicit block provider flush callback.
 */
#ifndef CNOR_BLOCK_FLUSH_H
#define CNOR_BLOCK_FLUSH_H
#include <stdbool.h>

/**
 * @brief Flush buffered writes within the provider's durability guarantees.
 * @param[in,out] context Live serialized provider state.
 * @return true on successful flush.
 */
typedef bool (*cnor_block_flush_fn_t)(void *context);
#endif
