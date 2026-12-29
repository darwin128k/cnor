/**
 * @file
 * @brief ARM guest physical page allocator smoke test.
 */
#ifndef CNOR_VERSATILE_MEMORY_H
#define CNOR_VERSATILE_MEMORY_H
#include "cnor/boot/info.h"
#include <stdbool.h>

/**
 * @brief Allocate, touch, release and reuse actual ARM guest RAM.
 * @param[in] boot Normalized board memory map.
 * @return true when the portable allocator and identity RAM read/write work.
 */
bool
cnor_versatile_memory_test(const cnor_boot_info_t *boot);
#endif
