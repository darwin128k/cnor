/**
 * @file
 * @brief Read-only NOR access contract without program, erase or XIP assumptions.
 */
#ifndef CNOR_DEV_FLASH_NOR_H
#define CNOR_DEV_FLASH_NOR_H

#include "cnor/dev/flash/nor/state.h"

/**
 * @brief Read a byte interval after validating its entire extent.
 * The caller supplies writable ordinary storage and serializes access.
 * No flash mode changes, allocation or program/erase operation is exposed.
 * @param[in] nor Borrowed stable descriptor.
 * @param[in] offset Starting byte offset; the end is valid only for an empty read.
 * @param[out] data Writable destination, null permitted only when size is zero.
 * @param[in] size Requested byte count.
 * @return true on complete read or a valid empty interval.
 * Invalid requests never call the provider; a provider failure may leave partial output.
 */
lh_bool_t
cnor_dev_flash_nor_read(const cnor_dev_flash_nor_t *nor, lh_uint64_t offset, lh_uint8_t *data,
                        lh_size_t size);

#endif /* CNOR_DEV_FLASH_NOR_H */
