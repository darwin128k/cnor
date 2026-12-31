/**
 * @file
 * @brief Implementation of handoff validation.
 *
 * No platform APIs or allocation are required.
 */

#include "cnor/boot.h"
#include "cnor/memory/map.h"
#include "cnor/pixel.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_boot_validate(const cnor_boot_info_t *info)
{
    if (!info || info->version != CNOR_BOOT_VERSION ||
        !cnor_memory_map_validate(info->memory, info->memory_count))
    {
        return lh_bool_false;
    }

    if (info->framebuffer)
    {
        const cnor_framebuffer_t *fb = info->framebuffer;
        lh_u64_t bytes_per_pixel = cnor_pixel_size(fb->format);
        if (!bytes_per_pixel || !fb->width || !fb->height ||
            fb->stride < (lh_u64_t)fb->width * bytes_per_pixel ||
            fb->size < (lh_u64_t)fb->stride * fb->height || fb->size > LH_U64_T_MAX - fb->base)
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}
