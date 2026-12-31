/**
 * @file lh/draw/pixel/format/test.c
 * @brief Verify that pixel encodings are distinct, nonzero and have exact byte widths.
 */
#include "lh/draw/pixel/format.h"

/**
 * @brief Check the encoding identifiers and their byte widths.
 * @return Zero for success.
 */
int
main(void)
{
    lh_draw_pixel_format_t rgbx = LH_DRAW_PIXEL_RGBX8888;
    lh_draw_pixel_format_t bgrx = LH_DRAW_PIXEL_BGRX8888;
    lh_draw_pixel_format_t rgb565 = LH_DRAW_PIXEL_RGB565;
    if (!rgbx || !bgrx || !rgb565)
    {
        return 1;
    }
    if (rgbx == bgrx || rgbx == rgb565 || bgrx == rgb565)
    {
        return 2;
    }
    return LH_DRAW_PIXEL_8888_BYTES == 4u && LH_DRAW_PIXEL_RGB565_BYTES == 2u ? 0 : 3;
}
