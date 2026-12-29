/**
 * @file
 * @brief Implementation of handoff validation.
 *
 * No platform APIs or allocation are required.
 */

#include "cnor/boot.h"

bool
cnor_boot_validate(const cnor_boot_info_t *info)
{
    size_t i;
    uint64_t end = 0;

    if (!info || info->version != CNOR_BOOT_VERSION || !info->memory || !info->memory_count)
    {
        return false;
    }

    for (i = 0; i < info->memory_count; ++i)
    {
        const cnor_memory_range_t *range = &info->memory[i];
        if (!range->size || range->base < end || range->size > UINT64_MAX - range->base ||
            range->kind < CNOR_MEMORY_AVAILABLE || range->kind > CNOR_MEMORY_DEVICE)
        {
            return false;
        }
        end = range->base + range->size;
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
