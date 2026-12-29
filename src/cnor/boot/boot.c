/**
 * @file
 * @brief Implementation of handoff validation.
 *
 * No platform APIs or allocation are required.
 */

#include "cnor/boot.h"
#include "cnor/memory/map.h"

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
        uint64_t bytes_per_pixel;
        switch (fb->format)
        {
        case CNOR_PIXEL_RGBX8888:
        case CNOR_PIXEL_BGRX8888:
            bytes_per_pixel = CNOR_PIXEL_8888_BYTES;
            break;
        case CNOR_PIXEL_RGB565:
            bytes_per_pixel = CNOR_PIXEL_RGB565_BYTES;
            break;
        default:
            return false;
        }
        if (!fb->width || !fb->height || fb->stride < (uint64_t)fb->width * bytes_per_pixel ||
            fb->size < (uint64_t)fb->stride * fb->height || fb->size > UINT64_MAX - fb->base)
        {
            return false;
        }
    }
    return true;
}
