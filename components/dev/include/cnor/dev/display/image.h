/**
 * @file
 * @brief Borrowed packed pixel rows for a rectangular update.
 */
#ifndef CNOR_DEV_DISPLAY_IMAGE_H
#define CNOR_DEV_DISPLAY_IMAGE_H

#include "lh/draw/pixel/format.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

/**
 * @brief Source pixels beginning at the top-left of the requested region.
 * Rows may include padding. The caller owns the bytes throughout the update.
 */
struct cnor_dev_display_image
{
    /**
     * @brief Readable source bytes, never a physical or device address.
     */
    const lh_uint8_t *pixels;
    /**
     * @brief Accessible extent of the source in bytes.
     */
    lh_size_t size;
    /**
     * @brief Byte distance between consecutive source rows.
     */
    lh_size_t stride;
    /**
     * @brief Source encoding; must match the installed display mode.
     */
    lh_draw_pixel_format_t format;
};
/**
 * @brief Alias for a borrowed image.
 */
typedef struct cnor_dev_display_image cnor_dev_display_image_t;

#endif /* CNOR_DEV_DISPLAY_IMAGE_H */
