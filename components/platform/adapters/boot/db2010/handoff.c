/**
 * @file
 * @brief Translate explicit DB2010 RAM bounds into the unchanged boot contract.
 */
#include "adapters/boot/db2010/handoff.h"
#include "cnor/boot.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_bool_t
cnor_db2010_handoff(lh_u64_t image_end, cnor_memory_range_t *ranges, cnor_boot_info_t *boot)
{
    lh_u64_t end = (lh_u64_t)CNOR_DB2010_RAM_BASE + CNOR_DB2010_RAM_BYTES;
    if (!ranges || !boot || image_end <= CNOR_DB2010_RAM_BASE || image_end >= end)
    {
        return lh_bool_false;
    }
    ranges[0].base = 0;
    ranges[0].size = CNOR_DB2010_ITCM_BYTES;
    ranges[0].kind = CNOR_MEMORY_RESERVED;
    ranges[1].base = CNOR_DB2010_RAM_BASE;
    ranges[1].size = image_end - CNOR_DB2010_RAM_BASE;
    ranges[1].kind = CNOR_MEMORY_RESERVED;
    ranges[2].base = image_end;
    ranges[2].size = end - image_end;
    ranges[2].kind = CNOR_MEMORY_AVAILABLE;
    boot->version = CNOR_BOOT_VERSION;
    boot->memory = ranges;
    boot->memory_count = CNOR_DB2010_BOOT_RANGES;
    boot->framebuffer = lh_null;
    return cnor_boot_validate(boot);
}
