/**
 * @file
 * @brief Bounded rectangular display updates with no hardware assumptions.
 */
#include "cnor/dev/display.h"
#include "cnor/pixel.h"
#include "lh/core/util/interval.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/mul.h"
#include "lh/core/size.h"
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
    /* A pixel takes a few bytes, so a row of 32-bit width always fits 64 bits. */
    lh_u64_t row = (lh_u64_t)region->width * bytes;
    lh_u64_t high;
    lh_u64_t offset = lh_numeric_mul_u64_full(region->height - 1u, image->stride, &high);
    if (!bytes || image->stride < row || high ||
        !lh_interval_ropen_contains_range_by_size(0u, image->size, offset, row))
    {
        return lh_bool_false;
    }
    return display->present(display->context, region, image);
}
