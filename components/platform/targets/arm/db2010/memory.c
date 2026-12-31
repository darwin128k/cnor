/**
 * @file
 * @brief Use the portable allocator over the model's real external RAM.
 */
#include "targets/arm/db2010/memory.h"
#include "targets/arm/db2010/layout.h"
#include "lh/numeric/fixed/types.h"
#include "lh/address/types.h"
#include "lh/address/limits.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

/**
 * @brief Exclusive end of reserved linked image.
 */
extern lh_uint8_t cnor_db2010_image_end[];
/**
 * @brief Caller-owned slots for all external RAM pages.
 */
static cnor_physical_page_t pages[CNOR_DB2010_PAGES];

lh_bool_t
cnor_db2010_memory_test(const cnor_boot_info_t *boot, cnor_physical_t *physical)
{
    cnor_physical_config_t config = {{CNOR_DB2010_RAM_BASE, CNOR_DB2010_RAM_BYTES},
                                     CNOR_DB2010_PAGE_BYTES,
                                     boot->memory,
                                     boot->memory_count,
                                     LH_NULL,
                                     0};
    lh_uint64_t a, b, reused;
    if (!cnor_physical_init(physical, pages, CNOR_DB2010_PAGES, &config) ||
        !cnor_physical_allocate(physical, &a) || !cnor_physical_allocate(physical, &b) || a == b ||
        a < (lh_uintptr_t)cnor_db2010_image_end || b < (lh_uintptr_t)cnor_db2010_image_end ||
        a > LH_UINTPTR_MAX || b > LH_UINTPTR_MAX)
    {
        return LH_FALSE;
    }
    volatile lh_uint32_t *first = (volatile lh_uint32_t *)(lh_uintptr_t)a;
    volatile lh_uint32_t *second = (volatile lh_uint32_t *)(lh_uintptr_t)b;
    *first = CNOR_DB2010_PATTERN_A;
    *second = CNOR_DB2010_PATTERN_B;
    return *first == CNOR_DB2010_PATTERN_A && *second == CNOR_DB2010_PATTERN_B &&
           cnor_physical_release(physical, a) && cnor_physical_release(physical, b) &&
           cnor_physical_allocate(physical, &reused) && reused == a &&
           cnor_physical_release(physical, reused);
}
