/**
 * @file
 * @brief Fixed display mode, independent of the transport and rendering engine.
 */
#ifndef CNOR_DISPLAY_MODE_H
#define CNOR_DISPLAY_MODE_H

#include "cnor/pixel/format.h"
#include "cnor/types/numeric.h"

/**
 * @brief Visible display extent and accepted pixel encoding.
 */
struct cnor_display_mode
{
    /** 
     * @brief Width in pixels.
     */
    cnor_uint32_t width;
    /**
     * @brief Height in pixels.
     */
    cnor_uint32_t height;
    /**
     * @brief Encoding accepted by the display backend.
     */
    cnor_pixel_format_t format;
};
/**
 * @brief Alias for the fixed display mode.
 */
typedef struct cnor_display_mode cnor_display_mode_t;

#endif /* CNOR_DISPLAY_MODE_H */
