/**
 * @file
 * @brief ARM guest physical page allocator smoke test.
 */
#ifndef CNOR_VERSATILE_MEMORY_H
#define CNOR_VERSATILE_MEMORY_H

#include "cnor/boot/info.h"
#include "cnor/memory/physical.h"
#include "cnor/types/boolean.h"

/**
 * @brief Allocate, touch, release and reuse actual ARM guest RAM.
 * @param[in] boot Normalized board memory map.
 * @param[out] physical Initialized allocator, valid after success.
 * @return true when the portable allocator and identity RAM read/write work.
 */
cnor_bool_t
cnor_versatile_memory_test(const cnor_boot_info_t *boot, cnor_physical_t *physical);

#endif /* CNOR_VERSATILE_MEMORY_H */
