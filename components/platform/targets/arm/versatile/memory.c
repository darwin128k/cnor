/**
 * @file
 * @brief Reuse the portable allocator on the ARM flat address space.
 */
#include "targets/arm/versatile/memory.h"
#include "targets/arm/versatile/layout.h"
#include "cnor/memory/physical.h"
#include "cnor/types/numeric.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Exclusive end of reserved low memory and linked image.
 */
extern cnor_uint8_t cnor_arm_image_end[];

/**
 * @brief Bounded caller-owned page state storage.
 */
static cnor_physical_page_t pages[CNOR_VERSATILE_PAGE_COUNT];

cnor_bool_t
cnor_versatile_memory_test(const cnor_boot_info_t *boot, cnor_physical_t *physical)
{
    cnor_physical_config_t config = {
        {CNOR_VERSATILE_ARENA_BASE, CNOR_VERSATILE_ARENA_LIMIT - CNOR_VERSATILE_ARENA_BASE},
        CNOR_VERSATILE_PAGE_SIZE,
        boot->memory,
        boot->memory_count,
        CNOR_NULL,
        0};
    cnor_uint64_t address;
    if (!cnor_physical_init(physical, pages, CNOR_VERSATILE_PAGE_COUNT, &config) ||
        !cnor_physical_allocate(physical, &address) ||
        address < (cnor_uintptr_t)cnor_arm_image_end || address > CNOR_UINTPTR_MAX ||
        address >= CNOR_VERSATILE_ARENA_LIMIT)
    {
        return CNOR_FALSE;
    }
    volatile cnor_uint32_t *word = (volatile cnor_uint32_t *)(cnor_uintptr_t)address;
    *word = CNOR_VERSATILE_RAM_PATTERN;
    cnor_uint64_t reused;
    return *word == CNOR_VERSATILE_RAM_PATTERN && cnor_physical_release(physical, address) &&
           cnor_physical_allocate(physical, &reused) && reused == address &&
           cnor_physical_release(physical, reused);
}
