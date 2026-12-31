/**
 * @file
 * @brief Borrowed validated ELF32 executable view.
 */
#ifndef CNOR_ELF32_STATE_H
#define CNOR_ELF32_STATE_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Validated executable metadata.
 *
 * The bounded input must remain immutable and live while this view is used.
 */
struct cnor_elf32
{
    /**
     * @brief Borrowed executable file bytes.
     */
    const lh_u8_t *bytes;
    /**
     * @brief File length in bytes.
     */
    lh_usize_t size;
    /**
     * @brief Validated executable entry virtual address.
     */
    lh_u32_t entry;
    /**
     * @brief File offset of program header table.
     */
    lh_usize_t table;
    /**
     * @brief Number of program headers, including unused entries.
     */
    lh_usize_t count;
};
/**
 * @brief Alias for a validated ELF32 view.
 */
typedef struct cnor_elf32 cnor_elf32_t;

#endif /* CNOR_ELF32_STATE_H */
