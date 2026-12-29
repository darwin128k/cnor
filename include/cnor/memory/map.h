/**
 * @file
 * @brief Validation of a normalized physical memory map.
 */
#ifndef CNOR_MEMORY_MAP_H
#define CNOR_MEMORY_MAP_H
#include <stdbool.h>
#include <stddef.h>
#include "cnor/memory/range.h"

/**
 * @brief Validate a nonempty sorted map of disjoint physical ranges.
 * @param[in] ranges Borrowed array of readable descriptors.
 * @param[in] count Number of descriptors.
 * @return true for a valid map, false for overlap, overflow or invalid classification.
 */
bool
cnor_memory_map_validate(const cnor_memory_range_t *ranges, size_t count);
#endif
