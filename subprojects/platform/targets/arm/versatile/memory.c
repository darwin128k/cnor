/**
 * @file
 * @brief Reuse the portable allocator on the ARM flat address space.
 */
#include "targets/arm/versatile/memory.h"
#include "targets/arm/versatile/layout.h"
#include "cnor/memory/physical.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Exclusive end of reserved low memory and linked image.
 */
extern uint8_t cnor_arm_image_end[];

/**
 * @brief Bounded caller-owned page state storage.
 */
static cnor_physical_page_t pages[CNOR_VERSATILE_PAGE_COUNT];

bool
cnor_versatile_memory_test(const cnor_boot_info_t *boot, cnor_physical_t *physical)
{
    cnor_physical_config_t config = {
        {CNOR_VERSATILE_ARENA_BASE, CNOR_VERSATILE_ARENA_LIMIT - CNOR_VERSATILE_ARENA_BASE},
        CNOR_VERSATILE_PAGE_SIZE,
        boot->memory,
        boot->memory_count,
        NULL,
        0};
    uint64_t address;
    if (!cnor_physical_init(physical, pages, CNOR_VERSATILE_PAGE_COUNT, &config) ||
        !cnor_physical_allocate(physical, &address) || address < (uintptr_t)cnor_arm_image_end ||
        address > UINTPTR_MAX || address >= CNOR_VERSATILE_ARENA_LIMIT)
    {
        return false;
    }
    volatile uint32_t *word = (volatile uint32_t *)(uintptr_t)address;
    *word = CNOR_VERSATILE_RAM_PATTERN;
    uint64_t reused;
    return *word == CNOR_VERSATILE_RAM_PATTERN && cnor_physical_release(physical, address) &&
           cnor_physical_allocate(physical, &reused) && reused == address &&
           cnor_physical_release(physical, reused);
}
