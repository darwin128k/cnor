/**
 * @file
 * @brief Memory-mapped NOR array read adapter.
 */
#ifndef CNOR_FLASH_NOR_MAPPED_H
#define CNOR_FLASH_NOR_MAPPED_H

#include "cnor/flash/nor/state.h"
#include "cnor/types/address.h"

/**
 * @brief Stable binding of a native NOR array in read-array mode.
 * Must not be copied or moved after initialization; the descriptor refers to this state.
 * The platform guarantees a readable device extent throughout use.
 */
struct cnor_flash_nor_mapped
{
    /**
     * @brief Nonzero native array base.
     */
    cnor_uintptr_t base;
    /**
     * @brief Mapped byte count.
     */
    cnor_size_t length;
    /**
     * @brief Borrowed public NOR descriptor bound to this state.
     */
    cnor_flash_nor_t nor;
};
/**
 * @brief Alias for memory-mapped NOR state.
 */
typedef struct cnor_flash_nor_mapped cnor_flash_nor_mapped_t;

/**
 * @brief Bind an already mapped NOR array without touching registers or flash.
 * The caller owns stable state and guarantees the nonzero address range is a NOR
 * read-array mapping supporting byte reads. No CFI discovery or mode change occurs.
 * @param[out] mapped Writable stable state, unchanged on failure.
 * @param[in] base Nonzero native byte address.
 * @param[in] length Nonzero readable byte extent.
 * @return true on valid address geometry.
 */
cnor_bool_t
cnor_flash_nor_mapped_init(cnor_flash_nor_mapped_t *mapped, cnor_uintptr_t base,
                           cnor_size_t length);

#endif /* CNOR_FLASH_NOR_MAPPED_H */
