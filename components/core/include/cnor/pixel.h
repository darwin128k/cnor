/**
 * @file
 * @brief Common pixel encoding properties, independent of boot and graphics.
 */
#ifndef CNOR_PIXEL_H
#define CNOR_PIXEL_H

#include "lh/core/size.h"
#include "cnor/pixel/format.h"

/**
 * @brief Obtain the number of bytes occupied by one encoded pixel.
 * @param[in] format Pixel encoding.
 * @return Byte width, or zero for an unknown encoding.
 */
lh_usize_t
cnor_pixel_size(cnor_pixel_format_t format);

#endif /* CNOR_PIXEL_H */
