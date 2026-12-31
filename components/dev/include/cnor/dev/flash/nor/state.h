/**
 * @file
 * @brief Borrowed read-only NOR array descriptor.
 */
#ifndef CNOR_DEV_FLASH_NOR_STATE_H
#define CNOR_DEV_FLASH_NOR_STATE_H

#include "cnor/dev/flash/nor/callback.h"

/**
 * @brief Byte-addressed NOR data source, independent of any filesystem or mapping.
 * The provider owns the array, transport and context throughout use.
 */
struct cnor_dev_flash_nor
{
    /**
     * @brief Nonzero total byte capacity.
     */
    lh_uint64_t capacity;
    /**
     * @brief Required complete-read callback.
     */
    cnor_dev_flash_nor_read_fn_t read;
    /**
     * @brief Borrowed provider context; may be null if the callback permits it.
     */
    void *context;
};
/**
 * @brief Alias for the NOR array descriptor.
 */
typedef struct cnor_dev_flash_nor cnor_dev_flash_nor_t;

#endif /* CNOR_DEV_FLASH_NOR_STATE_H */
