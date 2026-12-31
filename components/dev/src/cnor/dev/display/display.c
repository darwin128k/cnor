/**
 * @file
 * @brief Bounded rectangular display updates with no hardware assumptions.
 */
#include "cnor/dev/display.h"
#include "lh/draw/pixel.h"
#include "lh/math/multiply.h"
#include "lh/math/range.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include "lh/bool.h"

lh_bool_t
cnor_dev_display_present(const cnor_dev_display_t *display, const cnor_dev_display_region_t *region,
                         const cnor_dev_display_image_t *image)
{
    if (!display || !display->present || !region || !image || !image->pixels || !region->width ||
        !region->height || region->x >= display->mode.width || region->y >= display->mode.height ||
        region->width > display->mode.width - region->x ||
        region->height > display->mode.height - region->y || image->format != display->mode.format)
    {
        return LH_FALSE;
    }
    lh_size_t bytes = lh_draw_pixel_size(image->format);
    lh_size_t row;
    lh_size_t offset;
#if LH_SIZE_MAX < LH_UINT32_MAX
    if (region->width > LH_SIZE_MAX || region->height - 1u > LH_SIZE_MAX)
    {
        return LH_FALSE;
    }

#endif /* LH_SIZE_MAX < LH_UINT32_MAX */
    if (!bytes || !lh_math_multiply_size((lh_size_t)region->width, bytes, &row) ||
        image->stride < row ||
        !lh_math_multiply_size((lh_size_t)(region->height - 1u), image->stride, &offset) ||
        !lh_math_range_size(image->size, offset, row))
    {
        return LH_FALSE;
    }
    return display->present(display->context, region, image);
}
