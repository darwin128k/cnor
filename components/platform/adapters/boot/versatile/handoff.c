/**
 * @file
 * @brief Direct-loader boot map adapter for a configured virtual ARM board.
 */
#include "adapters/boot/versatile/handoff.h"
#include "cnor/boot.h"
#include "lh/numeric/fixed/types.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

lh_bool_t
cnor_versatile_handoff(lh_uint64_t ram_size, lh_uint64_t image_end, cnor_memory_range_t *ranges,
                       cnor_boot_info_t *boot)
{
    if (!ranges || !boot || !image_end || image_end >= ram_size)
    {
        return LH_FALSE;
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
    boot->framebuffer = LH_NULL;
    return cnor_boot_validate(boot);
}
