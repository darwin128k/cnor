#include "cnor/boot.h"

int cnor_boot_validate(const struct cnor_boot_info *info)
{
    size_t i;
    uint64_t end = 0;

    if (!info || info->version != CNOR_BOOT_VERSION ||
        !info->memory || !info->memory_count)
        return 0;

    for (i = 0; i < info->memory_count; ++i) {
        const struct cnor_memory_range *range = &info->memory[i];
        if (!range->size || range->base < end ||
            range->size > UINT64_MAX - range->base ||
            range->kind < CNOR_MEMORY_AVAILABLE ||
            range->kind > CNOR_MEMORY_DEVICE)
            return 0;
        end = range->base + range->size;
    }

    if (info->framebuffer) {
        const struct cnor_framebuffer *fb = info->framebuffer;
        uint64_t bytes_per_pixel;
        switch (fb->format) {
        case CNOR_PIXEL_RGBX8888:
        case CNOR_PIXEL_BGRX8888:
            bytes_per_pixel = 4;
            break;
        case CNOR_PIXEL_RGB565:
            bytes_per_pixel = 2;
            break;
        default:
            return 0;
        }
        if (!fb->width || !fb->height ||
            fb->stride < (uint64_t)fb->width * bytes_per_pixel ||
            fb->size < (uint64_t)fb->stride * fb->height ||
            fb->size > UINT64_MAX - fb->base)
            return 0;
    }
    return 1;
}
