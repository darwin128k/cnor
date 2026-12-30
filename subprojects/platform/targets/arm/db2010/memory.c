/**
 * @file
 * @brief Use the portable allocator over the model's real external RAM.
 */
#include "targets/arm/db2010/memory.h"
#include "targets/arm/db2010/layout.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Exclusive end of reserved linked image.
 */
extern uint8_t cnor_db2010_image_end[];
/**
 * @brief Caller-owned slots for all external RAM pages.
 */
static cnor_physical_page_t pages[CNOR_DB2010_PAGES];

bool
cnor_db2010_memory_test(const cnor_boot_info_t *boot, cnor_physical_t *physical)
{
    cnor_physical_config_t config = {{CNOR_DB2010_RAM_BASE, CNOR_DB2010_RAM_BYTES},
                                     CNOR_DB2010_PAGE_BYTES,
                                     boot->memory,
                                     boot->memory_count,
                                     NULL,
                                     0};
    uint64_t a, b, reused;
    if (!cnor_physical_init(physical, pages, CNOR_DB2010_PAGES, &config) ||
        !cnor_physical_allocate(physical, &a) || !cnor_physical_allocate(physical, &b) || a == b ||
        a < (uintptr_t)cnor_db2010_image_end || b < (uintptr_t)cnor_db2010_image_end ||
        a > UINTPTR_MAX || b > UINTPTR_MAX)
    {
        return false;
    }
    volatile uint32_t *first = (volatile uint32_t *)(uintptr_t)a;
    volatile uint32_t *second = (volatile uint32_t *)(uintptr_t)b;
    *first = CNOR_DB2010_PATTERN_A;
    *second = CNOR_DB2010_PATTERN_B;
    return *first == CNOR_DB2010_PATTERN_A && *second == CNOR_DB2010_PATTERN_B &&
           cnor_physical_release(physical, a) && cnor_physical_release(physical, b) &&
           cnor_physical_allocate(physical, &reused) && reused == a &&
           cnor_physical_release(physical, reused);
}
