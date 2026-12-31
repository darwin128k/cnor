/**
 * @file lh/pixel/test.c
 * @brief Verify the byte width of every pixel encoding and rejection of unknown ones.
 */
#include "lh/pixel.h"

/**
 * @brief Check known encodings and both neighbors of the declared range.
 * @return Zero for success.
 */
int
main(void)
{
    if (lh_pixel_size(LH_PIXEL_RGBX8888) != 4u || lh_pixel_size(LH_PIXEL_BGRX8888) != 4u ||
        lh_pixel_size(LH_PIXEL_RGB565) != 2u)
    {
        return 1;
    }
    if (lh_pixel_size((lh_pixel_format_t)0) != 0u ||
        lh_pixel_size((lh_pixel_format_t)(LH_PIXEL_RGB565 + 1)) != 0u)
    {
        return 2;
    }
    return 0;
}
