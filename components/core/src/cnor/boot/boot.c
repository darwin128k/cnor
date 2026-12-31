/**
 * @file
 * @brief Implementation of handoff validation.
 *
 * No platform APIs or allocation are required.
 */

#include "cnor/boot.h"
#include "cnor/memory/map.h"
#include "lh/draw/pixel.h"
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/bool.h"

lh_bool_t
cnor_boot_validate(const cnor_boot_info_t *info)
{
    if (!info || info->version != CNOR_BOOT_VERSION ||
        !cnor_memory_map_validate(info->memory, info->memory_count))
    {
        return LH_FALSE;
    }

    if (info->framebuffer)
    {
        const cnor_framebuffer_t *fb = info->framebuffer;
        lh_uint64_t bytes_per_pixel = lh_draw_pixel_size(fb->format);
        if (!bytes_per_pixel || !fb->width || !fb->height ||
            fb->stride < (lh_uint64_t)fb->width * bytes_per_pixel ||
            fb->size < (lh_uint64_t)fb->stride * fb->height || fb->size > LH_UINT64_MAX - fb->base)
        {
            return LH_FALSE;
        }
    }
    return LH_TRUE;
}
