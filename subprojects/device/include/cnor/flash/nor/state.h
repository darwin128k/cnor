/**
 * @file
 * @brief Borrowed read-only NOR array descriptor.
 */
#ifndef CNOR_FLASH_NOR_STATE_H
#define CNOR_FLASH_NOR_STATE_H

#include "cnor/flash/nor/callback.h"

/**
 * @brief Byte-addressed NOR data source, independent of any filesystem or mapping.
 * The provider owns the array, transport and context throughout use.
 */
struct cnor_flash_nor
{
    /**
     * @brief Nonzero total byte capacity.
     */
    cnor_uint64_t capacity;
    /**
     * @brief Required complete-read callback.
     */
    cnor_flash_nor_read_fn_t read;
    /**
     * @brief Borrowed provider context; may be null if the callback permits it.
     */
    void *context;
};
/**
 * @brief Alias for the NOR array descriptor.
 */
typedef struct cnor_flash_nor cnor_flash_nor_t;

#endif /* CNOR_FLASH_NOR_STATE_H */
