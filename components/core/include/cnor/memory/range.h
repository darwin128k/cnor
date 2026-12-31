/**
 * @file
 * @brief Description of one physical memory interval.
 *
 * The interval begins at base and covers size bytes.
 */

#ifndef CNOR_MEMORY_RANGE_H
#define CNOR_MEMORY_RANGE_H

#include "cnor/memory/kind.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Description of one physical memory interval.
 * The interval begins at base and covers size bytes.
 */
struct cnor_memory_range
{
    /**
     * @brief Starting physical address in bytes.
     */
    lh_uint64_t base;
    /**
     * @brief Nonzero length in bytes.
     */
    lh_uint64_t size;
    /**
     * @brief Memory classification.
     */
    cnor_memory_kind_t kind;
};
/**
 * @brief Alias for the named structure.
 */
typedef struct cnor_memory_range cnor_memory_range_t;

#endif /* CNOR_MEMORY_RANGE_H */
