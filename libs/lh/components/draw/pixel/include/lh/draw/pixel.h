/**
 * @file
 * @brief Common pixel encoding properties, independent of boot and graphics.
 */
#ifndef LH_DRAW_PIXEL_H
#define LH_DRAW_PIXEL_H

#include "lh/size/types.h"
#include "lh/draw/pixel/format.h"

/**
 * @brief Obtain the number of bytes occupied by one encoded pixel.
 * @param[in] format Pixel encoding.
 * @return Byte width, or zero for an unknown encoding.
 */
lh_size_t
lh_draw_pixel_size(lh_draw_pixel_format_t format);

#endif /* LH_DRAW_PIXEL_H */
