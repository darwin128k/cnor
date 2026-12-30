/**
 * @file
 * @brief Translate explicit DB2010 RAM bounds into the unchanged boot contract.
 */
#include "adapters/boot/db2010/handoff.h"
#include "cnor/boot.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_bool_t
cnor_db2010_handoff(cnor_uint64_t image_end, cnor_memory_range_t *ranges, cnor_boot_info_t *boot)
{
    cnor_uint64_t end = (cnor_uint64_t)CNOR_DB2010_RAM_BASE + CNOR_DB2010_RAM_BYTES;
    if (!ranges || !boot || image_end <= CNOR_DB2010_RAM_BASE || image_end >= end)
    {
        return CNOR_FALSE;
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
    boot->framebuffer = CNOR_NULL;
    return cnor_boot_validate(boot);
}
