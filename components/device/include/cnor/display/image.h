/**
 * @file
 * @brief Borrowed packed pixel rows for a rectangular update.
 */
#ifndef CNOR_DISPLAY_IMAGE_H
#define CNOR_DISPLAY_IMAGE_H

#include "cnor/pixel/format.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief Source pixels beginning at the top-left of the requested region.
 * Rows may include padding. The caller owns the bytes throughout the update.
 */
struct cnor_display_image
{
    /**
     * @brief Readable source bytes, never a physical or device address.
     */
    const cnor_uint8_t *pixels;
    /**
     * @brief Accessible extent of the source in bytes.
     */
    cnor_size_t size;
    /**
     * @brief Byte distance between consecutive source rows.
     */
    cnor_size_t stride;
    /**
     * @brief Source encoding; must match the installed display mode.
     */
    cnor_pixel_format_t format;
};
/**
 * @brief Alias for a borrowed image.
 */
typedef struct cnor_display_image cnor_display_image_t;

#endif /* CNOR_DISPLAY_IMAGE_H */
