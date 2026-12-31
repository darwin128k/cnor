/**
 * @file
 * @brief Supported framebuffer pixel formats.
 *
 * Each format defines byte width and ordering per pixel.
 */

#ifndef LH_DRAW_PIXEL_FORMAT_H
#define LH_DRAW_PIXEL_FORMAT_H

/**
 * @brief Supported framebuffer pixel formats.
 * Each format defines byte width and ordering per pixel.
 */
enum lh_draw_pixel_format
{
    /**
     * @brief Four bytes per pixel: red, green, blue, unused.
     */
    LH_DRAW_PIXEL_RGBX8888 = 1,
    /**
     * @brief Four bytes per pixel: blue, green, red, unused.
     */
    LH_DRAW_PIXEL_BGRX8888,
    /**
     * @brief Little-endian sixteen-bit RGB with 5 red, 6 green and 5 blue bits.
     */
    LH_DRAW_PIXEL_RGB565
};
/**
 * @brief Alias for the named enumeration.
 */
typedef enum lh_draw_pixel_format lh_draw_pixel_format_t;

/**
 * @brief Byte width of RGBX8888 or BGRX8888 pixels.
 */
#ifndef LH_DRAW_PIXEL_8888_BYTES
#    define LH_DRAW_PIXEL_8888_BYTES 4u
#endif /* LH_DRAW_PIXEL_8888_BYTES */

/**
 * @brief Byte width of RGB565 pixels.
 */
#ifndef LH_DRAW_PIXEL_RGB565_BYTES
#    define LH_DRAW_PIXEL_RGB565_BYTES 2u
#endif /* LH_DRAW_PIXEL_RGB565_BYTES */

#endif /* LH_DRAW_PIXEL_FORMAT_H */
