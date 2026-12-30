/**
 * @file
 * @brief Shared pixel encoding size calculation.
 */
#include "cnor/pixel.h"

cnor_size_t
cnor_pixel_size(cnor_pixel_format_t format)
{
    switch (format)
    {
    case CNOR_PIXEL_RGBX8888:
    case CNOR_PIXEL_BGRX8888:
        return CNOR_PIXEL_8888_BYTES;
    case CNOR_PIXEL_RGB565:
        return CNOR_PIXEL_RGB565_BYTES;
    default:
        return 0;
    }
}
