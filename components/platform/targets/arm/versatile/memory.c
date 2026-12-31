/**
 * @file
 * @brief Reuse the portable allocator on the ARM flat address space.
 */
#include "targets/arm/versatile/memory.h"
#include "targets/arm/versatile/layout.h"
#include "cnor/memory/physical.h"
#include "lh/numeric/fixed/types.h"
#include "lh/address/types.h"
#include "lh/address/limits.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

/**
 * @brief Exclusive end of reserved low memory and linked image.
 */
extern lh_uint8_t cnor_arm_image_end[];

/**
 * @brief Bounded caller-owned page state storage.
 */
static cnor_physical_page_t pages[CNOR_VERSATILE_PAGE_COUNT];

lh_bool_t
cnor_versatile_memory_test(const cnor_boot_info_t *boot, cnor_physical_t *physical)
{
    cnor_physical_config_t config = {
        {CNOR_VERSATILE_ARENA_BASE, CNOR_VERSATILE_ARENA_LIMIT - CNOR_VERSATILE_ARENA_BASE},
        CNOR_VERSATILE_PAGE_SIZE,
        boot->memory,
        boot->memory_count,
        LH_NULL,
        0};
    lh_uint64_t address;
    if (!cnor_physical_init(physical, pages, CNOR_VERSATILE_PAGE_COUNT, &config) ||
        !cnor_physical_allocate(physical, &address) || address < (lh_uintptr_t)cnor_arm_image_end ||
        address > LH_UINTPTR_MAX || address >= CNOR_VERSATILE_ARENA_LIMIT)
    {
        return LH_FALSE;
    }
    volatile lh_uint32_t *word = (volatile lh_uint32_t *)(lh_uintptr_t)address;
    *word = CNOR_VERSATILE_RAM_PATTERN;
    lh_uint64_t reused;
    return *word == CNOR_VERSATILE_RAM_PATTERN && cnor_physical_release(physical, address) &&
           cnor_physical_allocate(physical, &reused) && reused == address &&
           cnor_physical_release(physical, reused);
}
