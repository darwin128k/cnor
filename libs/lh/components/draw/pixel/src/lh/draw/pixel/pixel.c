/**
 * @file
 * @brief Shared pixel encoding size calculation.
 */
#include "lh/draw/pixel.h"

lh_size_t
lh_draw_pixel_size(lh_draw_pixel_format_t format)
{
    switch (format)
    {
    case LH_DRAW_PIXEL_RGBX8888:
    case LH_DRAW_PIXEL_BGRX8888:
        return LH_DRAW_PIXEL_8888_BYTES;
    case LH_DRAW_PIXEL_RGB565:
        return LH_DRAW_PIXEL_RGB565_BYTES;
    default:
        return 0;
    }
}
