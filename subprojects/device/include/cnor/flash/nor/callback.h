/**
 * @file
 * @brief Read-only NOR byte access callback.
 */
#ifndef CNOR_FLASH_NOR_CALLBACK_H
#define CNOR_FLASH_NOR_CALLBACK_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Read a validated nonempty interval of a NOR array.
 * @param[in,out] context Borrowed provider state.
 * @param[in] offset Byte offset from the beginning of the array.
 * @param[out] data Writable, disjoint destination of size bytes.
 * @param[in] size Number of bytes to read.
 * @return true on complete transfer; false on failure, possibly partial output.
 */
typedef cnor_bool_t (*cnor_flash_nor_read_fn_t)(void *context, cnor_uint64_t offset,
                                                cnor_uint8_t *data, cnor_size_t size);

#endif /* CNOR_FLASH_NOR_CALLBACK_H */
