/**
 * @file
 * @brief Common pixel encoding properties, independent of boot and graphics.
 */
#ifndef LH_PIXEL_H
#define LH_PIXEL_H

#include "lh/size/types.h"
#include "lh/pixel/format.h"

/**
 * @brief Obtain the number of bytes occupied by one encoded pixel.
 * @param[in] format Pixel encoding.
 * @return Byte width, or zero for an unknown encoding.
 */
lh_size_t
lh_pixel_size(lh_pixel_format_t format);

#endif /* LH_PIXEL_H */
