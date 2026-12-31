/**
 * @file
 * @brief Optional physical framebuffer description.
 *
 * The adapter describes an existing framebuffer; the core does not access pixels.
 */

#ifndef CNOR_BOOT_FRAMEBUFFER_H
#define CNOR_BOOT_FRAMEBUFFER_H

#include "lh/draw/pixel/format.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Optional physical framebuffer description.
 * The adapter describes an existing framebuffer; the core does not access pixels.
 */
struct cnor_framebuffer
{
    /**
     * @brief Physical starting address.
     */
    lh_uint64_t base;
    /**
     * @brief Accessible extent in bytes.
     */
    lh_uint64_t size;
    /**
     * @brief Visible width in pixels.
     */
    lh_uint32_t width;
    /**
     * @brief Visible height in pixels.
     */
    lh_uint32_t height;
    /**
     * @brief Distance between rows in bytes.
     */
    lh_uint32_t stride;
    /**
     * @brief Pixel encoding.
     */
    lh_draw_pixel_format_t format;
};
/**
 * @brief Alias for the named structure.
 */
typedef struct cnor_framebuffer cnor_framebuffer_t;

#endif /* CNOR_BOOT_FRAMEBUFFER_H */
