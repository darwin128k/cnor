/**
 * @file
 * @brief Implementation of handoff validation.
 *
 * No platform APIs or allocation are required.
 */

#include "cnor/boot.h"
#include "cnor/memory/map.h"
#include "cnor/pixel.h"

bool
cnor_boot_validate(const cnor_boot_info_t *info)
{
    if (!info || info->version != CNOR_BOOT_VERSION ||
        !cnor_memory_map_validate(info->memory, info->memory_count))
    {
        return false;
    }

    if (info->framebuffer)
    {
        const cnor_framebuffer_t *fb = info->framebuffer;
        uint64_t bytes_per_pixel = cnor_pixel_size(fb->format);
        if (!bytes_per_pixel || !fb->width || !fb->height ||
            fb->stride < (uint64_t)fb->width * bytes_per_pixel ||
            fb->size < (uint64_t)fb->stride * fb->height || fb->size > UINT64_MAX - fb->base)
        {
            return false;
        }
    }
    return true;
}
