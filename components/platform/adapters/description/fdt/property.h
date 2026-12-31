/**
 * @file
 * @brief Borrowed bounded property value and lookup result.
 */
#ifndef CNOR_FDT_PROPERTY_H
#define CNOR_FDT_PROPERTY_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief Raw property bytes with explicitly bounded extent.
 */
struct cnor_fdt_property
{
    /**
     * @brief Readable value bytes.
     */
    const cnor_uint8_t *bytes;
    /**
     * @brief Length in bytes, possibly zero.
     */
    cnor_size_t size;
};
/**
 * @brief Alias for a property value.
 */
typedef struct cnor_fdt_property cnor_fdt_property_t;

/**
 * @brief Property lookup outcome.
 */
enum cnor_fdt_result
{
    /**
     * @brief Property was found exactly once.
     */
    CNOR_FDT_FOUND = 0,
    /**
     * @brief Property does not exist on the node.
     */
    CNOR_FDT_ABSENT,
    /**
     * @brief Invalid request, node or ambiguous property.
     */
    CNOR_FDT_INVALID
};
/**
 * @brief Alias for property lookup outcome.
 */
typedef enum cnor_fdt_result cnor_fdt_result_t;

#endif /* CNOR_FDT_PROPERTY_H */
