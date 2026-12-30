/**
 * @file
 * @brief Bounded rectangular display updates with no hardware assumptions.
 */
#include "cnor/display.h"
#include "cnor/pixel.h"
#include "cnor/math.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_display_present(const cnor_display_t *display, const cnor_display_region_t *region,
                     const cnor_display_image_t *image)
{
    if (!display || !display->present || !region || !image || !image->pixels || !region->width ||
        !region->height || region->x >= display->mode.width || region->y >= display->mode.height ||
        region->width > display->mode.width - region->x ||
        region->height > display->mode.height - region->y || image->format != display->mode.format)
    {
        return CNOR_FALSE;
    }
    cnor_size_t bytes = cnor_pixel_size(image->format);
    cnor_size_t row;
    cnor_size_t offset;
#if CNOR_SIZE_MAX < CNOR_UINT32_MAX
    if (region->width > CNOR_SIZE_MAX || region->height - 1u > CNOR_SIZE_MAX)
    {
        return CNOR_FALSE;
    }

#endif /* CNOR_SIZE_MAX < CNOR_UINT32_MAX */
    if (!bytes || !cnor_math_multiply_size((cnor_size_t)region->width, bytes, &row) ||
        image->stride < row ||
        !cnor_math_multiply_size((cnor_size_t)(region->height - 1u), image->stride, &offset) ||
        !cnor_math_range_size(image->size, offset, row))
    {
        return CNOR_FALSE;
    }
    return display->present(display->context, region, image);
}
