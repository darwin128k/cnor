/**
 * @file
 * @brief Direct-loader boot map adapter for a configured virtual ARM board.
 */
#include "adapters/boot/versatile/handoff.h"
#include "cnor/boot.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_bool_t
cnor_versatile_handoff(cnor_uint64_t ram_size, cnor_uint64_t image_end, cnor_memory_range_t *ranges,
                       cnor_boot_info_t *boot)
{
    if (!ranges || !boot || !image_end || image_end >= ram_size)
    {
        return CNOR_FALSE;
    }
    ranges[0].base = 0;
    ranges[0].size = image_end;
    ranges[0].kind = CNOR_MEMORY_RESERVED;
    ranges[1].base = image_end;
    ranges[1].size = ram_size - image_end;
    ranges[1].kind = CNOR_MEMORY_AVAILABLE;
    boot->version = CNOR_BOOT_VERSION;
    boot->memory = ranges;
    boot->memory_count = CNOR_VERSATILE_BOOT_RANGES;
    boot->framebuffer = CNOR_NULL;
    return cnor_boot_validate(boot);
}
