/**
 * @file
 * @brief Validation of a normalized physical memory map.
 */
#ifndef CNOR_MEMORY_MAP_H
#define CNOR_MEMORY_MAP_H

#include "cnor/memory/range.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Validate a nonempty sorted map of disjoint physical ranges.
 * @param[in] ranges Borrowed array of readable descriptors.
 * @param[in] count Number of descriptors.
 * @return true for a valid map, false for overlap, overflow or invalid classification.
 */
cnor_bool_t
cnor_memory_map_validate(const cnor_memory_range_t *ranges, cnor_size_t count);

#endif /* CNOR_MEMORY_MAP_H */
