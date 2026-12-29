/**
 * @file
 * @brief Versatile/PB native MMU composition.
 */
#ifndef CNOR_VERSATILE_VIRTUAL_H
#define CNOR_VERSATILE_VIRTUAL_H
#include "cnor/memory/physical.h"

/**
 * @brief Verify real ARM926 page mappings and shared alias and fault probes.
 * @param[in,out] physical Initialized allocator, exclusively accessed.
 * @return true after translation, fault retry and physical frame release.
 *
 * Requires masked interrupts and the MMU and both caches disabled.
 */
bool
cnor_versatile_virtual_test(cnor_physical_t *physical);
#endif
