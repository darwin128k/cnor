/**
 * @file
 * @brief Rectangular destination on a display.
 */
#ifndef CNOR_DISPLAY_REGION_H
#define CNOR_DISPLAY_REGION_H

#include "cnor/types/numeric.h"

/**
 * @brief Nonempty rectangle in display pixel coordinates.
 */
struct cnor_display_region
{
    /**
     * @brief Left edge in pixels.
     */
    cnor_uint32_t x;
    /**
     * @brief Top edge in pixels.
     */
    cnor_uint32_t y;
    /**
     * @brief Width in pixels.
     */
    cnor_uint32_t width;
    /**
     * @brief Height in pixels.
     */
    cnor_uint32_t height;
};
/**
 * @brief Alias for the rectangular destination.
 */
typedef struct cnor_display_region cnor_display_region_t;

#endif /* CNOR_DISPLAY_REGION_H */
