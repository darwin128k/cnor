/**
 * @file
 * @brief Fixed display mode, independent of the transport and rendering engine.
 */
#ifndef CNOR_DEV_DISPLAY_MODE_H
#define CNOR_DEV_DISPLAY_MODE_H

#include "lh/draw/pixel/format.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Visible display extent and accepted pixel encoding.
 */
struct cnor_dev_display_mode
{
    /** 
     * @brief Width in pixels.
     */
    lh_uint32_t width;
    /**
     * @brief Height in pixels.
     */
    lh_uint32_t height;
    /**
     * @brief Encoding accepted by the display backend.
     */
    lh_draw_pixel_format_t format;
};
/**
 * @brief Alias for the fixed display mode.
 */
typedef struct cnor_dev_display_mode cnor_dev_display_mode_t;

#endif /* CNOR_DEV_DISPLAY_MODE_H */
