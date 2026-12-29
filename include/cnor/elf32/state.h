/**
 * @file
 * @brief Borrowed validated ELF32 executable view.
 */
#ifndef CNOR_ELF32_STATE_H
#define CNOR_ELF32_STATE_H
#include <stdint.h>
#include <stddef.h>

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
    const uint8_t *bytes;
    /**
     * @brief File length in bytes.
     */
    size_t size;
    /**
     * @brief Validated executable entry virtual address.
     */
    uint32_t entry;
    /**
     * @brief File offset of program header table.
     */
    size_t table;
    /**
     * @brief Number of program headers, including unused entries.
     */
    size_t count;
};
/**
 * @brief Alias for a validated ELF32 view.
 */
typedef struct cnor_elf32 cnor_elf32_t;
#endif
