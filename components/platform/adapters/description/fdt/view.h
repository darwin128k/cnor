/**
 * @file
 * @brief Borrowed validated flattened Devicetree view.
 */
#ifndef CNOR_FDT_VIEW_H
#define CNOR_FDT_VIEW_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Immutable block ranges and root offset after complete validation.
 * The original blob must stay readable and unchanged while the view is used.
 */
struct cnor_fdt
{
    /**
     * @brief Readable structure block.
     */
    const lh_u8_t *structure;
    /**
     * @brief Structure block length in bytes.
     */
    lh_usize_t structure_size;
    /**
     * @brief Readable property name string table.
     */
    const lh_u8_t *strings;
    /**
     * @brief String table length in bytes.
     */
    lh_usize_t strings_size;
    /**
     * @brief Root node token offset relative to the structure block.
     */
    lh_usize_t root;
};
/**
 * @brief Alias for a flattened tree view.
 */
typedef struct cnor_fdt cnor_fdt_t;

#endif /* CNOR_FDT_VIEW_H */
