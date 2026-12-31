/**
 * @file lh/draw/pixel/test.c
 * @brief Verify the byte width of every pixel encoding and rejection of unknown ones.
 */
#include "lh/draw/pixel.h"

/**
 * @brief Check known encodings and both neighbors of the declared range.
 * @return Zero for success.
 */
int
main(void)
{
    if (lh_draw_pixel_size(LH_DRAW_PIXEL_RGBX8888) != 4u ||
        lh_draw_pixel_size(LH_DRAW_PIXEL_BGRX8888) != 4u ||
        lh_draw_pixel_size(LH_DRAW_PIXEL_RGB565) != 2u)
    {
        return 1;
    }
    if (lh_draw_pixel_size((lh_draw_pixel_format_t)0) != 0u ||
        lh_draw_pixel_size((lh_draw_pixel_format_t)(LH_DRAW_PIXEL_RGB565 + 1)) != 0u)
    {
        return 2;
    }
    return 0;
}
