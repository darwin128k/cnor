/**
 * @file
 * @brief Implementation of handoff validation.
 *
 * No platform APIs or allocation are required.
 */

#include "cnor/boot.h"
#include "cnor/memory/map.h"
#include "cnor/pixel.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_boot_validate(const cnor_boot_info_t *info)
{
    if (!info || info->version != CNOR_BOOT_VERSION ||
        !cnor_memory_map_validate(info->memory, info->memory_count))
    {
        return CNOR_FALSE;
    }

    if (info->framebuffer)
    {
        const cnor_framebuffer_t *fb = info->framebuffer;
        cnor_uint64_t bytes_per_pixel = cnor_pixel_size(fb->format);
        if (!bytes_per_pixel || !fb->width || !fb->height ||
            fb->stride < (cnor_uint64_t)fb->width * bytes_per_pixel ||
            fb->size < (cnor_uint64_t)fb->stride * fb->height ||
            fb->size > CNOR_UINT64_MAX - fb->base)
        {
            return CNOR_FALSE;
        }
    }
    return CNOR_TRUE;
}
