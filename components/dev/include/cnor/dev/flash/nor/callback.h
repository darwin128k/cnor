/**
 * @file
 * @brief Read-only NOR byte access callback.
 */
#ifndef CNOR_DEV_FLASH_NOR_CALLBACK_H
#define CNOR_DEV_FLASH_NOR_CALLBACK_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Read a validated nonempty interval of a NOR array.
 * @param[in,out] context Borrowed provider state.
 * @param[in] offset Byte offset from the beginning of the array.
 * @param[out] data Writable, disjoint destination of size bytes.
 * @param[in] size Number of bytes to read.
 * @return true on complete transfer; false on failure, possibly partial output.
 */
typedef lh_bool_t (*cnor_dev_flash_nor_read_fn_t)(void *context, lh_u64_t offset, lh_u8_t *data,
                                                  lh_usize_t size);

#endif /* CNOR_DEV_FLASH_NOR_CALLBACK_H */
