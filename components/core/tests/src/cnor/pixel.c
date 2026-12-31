/**
 * @file
 * @brief Verify the byte width of every pixel encoding and rejection of unknown ones.
 */
#include "cnor/pixel.h"

/**
 * @brief Check known encodings and both neighbors of the declared range.
 * @return Zero for success.
 */
int
main(void)
{
    if (cnor_pixel_size(CNOR_PIXEL_RGBX8888) != 4u || cnor_pixel_size(CNOR_PIXEL_BGRX8888) != 4u ||
        cnor_pixel_size(CNOR_PIXEL_RGB565) != 2u)
    {
        return 1;
    }
    if (cnor_pixel_size((cnor_pixel_format_t)0) != 0u ||
        cnor_pixel_size((cnor_pixel_format_t)(CNOR_PIXEL_RGB565 + 1)) != 0u)
    {
        return 2;
    }
    return 0;
}
