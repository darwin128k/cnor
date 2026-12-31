/**
 * @file
 * @brief Bounded rectangular display updates with no hardware assumptions.
 */
#include "cnor/dev/display.h"
#include "cnor/pixel.h"
#include "cnor/math/multiply.h"
#include "cnor/math/range.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_dev_display_present(const cnor_dev_display_t *display, const cnor_dev_display_region_t *region,
                         const cnor_dev_display_image_t *image)
{
    if (!display || !display->present || !region || !image || !image->pixels || !region->width ||
        !region->height || region->x >= display->mode.width || region->y >= display->mode.height ||
        region->width > display->mode.width - region->x ||
        region->height > display->mode.height - region->y || image->format != display->mode.format)
    {
        return lh_bool_false;
    }
    lh_usize_t bytes = cnor_pixel_size(image->format);
    lh_usize_t row;
    lh_usize_t offset;
#if LH_COMPILER_ARCH == LH_COMPILER_ARCH_16
    if (region->width > LH_USIZE_T_MAX || region->height - 1u > LH_USIZE_T_MAX)
    {
        return lh_bool_false;
    }

#endif /* LH_COMPILER_ARCH == LH_COMPILER_ARCH_16 */
    if (!bytes || !cnor_math_multiply_size((lh_usize_t)region->width, bytes, &row) ||
        image->stride < row ||
        !cnor_math_multiply_size((lh_usize_t)(region->height - 1u), image->stride, &offset) ||
        !cnor_math_range_size(image->size, offset, row))
    {
        return lh_bool_false;
    }
    return display->present(display->context, region, image);
}
