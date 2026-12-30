/**
 * @file
 * @brief Bounded rectangular display updates with no hardware assumptions.
 */
#include "cnor/display.h"
#include "cnor/pixel.h"
#include "cnor/math.h"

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
    size_t row;
    size_t offset;
#if SIZE_MAX < UINT32_MAX
    if (region->width > SIZE_MAX || region->height - 1u > SIZE_MAX)
    {
        return false;
    }
#endif
    if (!bytes || !cnor_math_multiply_size((size_t)region->width, bytes, &row) ||
        image->stride < row ||
        !cnor_math_multiply_size((size_t)(region->height - 1u), image->stride, &offset) ||
        !cnor_math_range_size(image->size, offset, row))
    {
        return false;
    }
    return display->present(display->context, region, image);
}
