/**
 * @file
 * @brief Bounded rectangular display updates with no hardware assumptions.
 */
#include "cnor/display.h"
#include "cnor/pixel.h"

bool
cnor_display_present(const cnor_display_t *display, const cnor_display_region_t *region,
                     const cnor_display_image_t *image)
{
    if (!display || !display->present || !region || !image || !image->pixels || !region->width ||
        !region->height || region->x >= display->mode.width || region->y >= display->mode.height ||
        region->width > display->mode.width - region->x ||
        region->height > display->mode.height - region->y || image->format != display->mode.format)
    {
        return false;
    }
    size_t bytes = cnor_pixel_size(image->format);
    if (!bytes || region->width > SIZE_MAX / bytes)
    {
        return false;
    }
    size_t row = (size_t)region->width * bytes;
    if (image->stride < row || image->size < row ||
        (uint64_t)(region->height - 1u) > (image->size - row) / image->stride)
    {
        return false;
    }
    return display->present(display->context, region, image);
}
