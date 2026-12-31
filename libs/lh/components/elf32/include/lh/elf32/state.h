/**
 * @file
 * @brief Borrowed validated ELF32 executable view.
 */
#ifndef LH_ELF32_STATE_H
#define LH_ELF32_STATE_H

#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

/**
 * @brief Validated executable metadata.
 *
 * The bounded input must remain immutable and live while this view is used.
 */
struct lh_elf32
{
    /**
     * @brief Borrowed executable file bytes.
     */
    const lh_uint8_t *bytes;
    /**
     * @brief File length in bytes.
     */
    lh_size_t size;
    /**
     * @brief Validated executable entry virtual address.
     */
    lh_uint32_t entry;
    /**
     * @brief File offset of program header table.
     */
    lh_size_t table;
    /**
     * @brief Number of program headers, including unused entries.
     */
    lh_size_t count;
};
/**
 * @brief Alias for a validated ELF32 view.
 */
typedef struct lh_elf32 lh_elf32_t;

#endif /* LH_ELF32_STATE_H */
