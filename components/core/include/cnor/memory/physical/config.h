/**
 * @file
 * @brief Configuration for a bounded physical page allocator.
 */
#ifndef CNOR_MEMORY_PHYSICAL_CONFIG_H
#define CNOR_MEMORY_PHYSICAL_CONFIG_H

#include "cnor/memory/range.h"
#include "cnor/memory/span.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief Policy for selecting pages within one caller-defined physical arena.
 */
struct cnor_physical_config
{
    /**
     * @brief Aligned arena start and length in bytes.
     */
    cnor_memory_span_t arena;
    /**
     * @brief Power-of-two page size in bytes.
     */
    cnor_uint32_t page_size;
    /**
     * @brief Borrowed normalized firmware memory map.
     */
    const cnor_memory_range_t *map;
    /**
     * @brief Number of map descriptors.
     */
    cnor_size_t map_count;
    /**
     * @brief Borrowed exclusion spans, possibly overlapping; NULL if count is zero.
     */
    const cnor_memory_span_t *reserved;
    /**
     * @brief Number of exclusion spans.
     */
    cnor_size_t reserved_count;
};
/**
 * @brief Alias for the allocator configuration.
 */
typedef struct cnor_physical_config cnor_physical_config_t;

#endif /* CNOR_MEMORY_PHYSICAL_CONFIG_H */
