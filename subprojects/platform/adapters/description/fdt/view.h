/**
 * @file
 * @brief Borrowed validated flattened Devicetree view.
 */
#ifndef CNOR_FDT_VIEW_H
#define CNOR_FDT_VIEW_H
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Immutable block ranges and root offset after complete validation.
 * The original blob must stay readable and unchanged while the view is used.
 */
struct cnor_fdt
{
    /**
     * @brief Readable structure block.
     */
    const uint8_t *structure;
    /**
     * @brief Structure block length in bytes.
     */
    size_t structure_size;
    /**
     * @brief Readable property name string table.
     */
    const uint8_t *strings;
    /**
     * @brief String table length in bytes.
     */
    size_t strings_size;
    /**
     * @brief Root node token offset relative to the structure block.
     */
    size_t root;
};
/**
 * @brief Alias for a flattened tree view.
 */
typedef struct cnor_fdt cnor_fdt_t;
#endif
