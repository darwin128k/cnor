/**
 * @file
 * @brief Rectangular destination on a display.
 */
#ifndef CNOR_DEV_DISPLAY_REGION_H
#define CNOR_DEV_DISPLAY_REGION_H

#include "lh/numeric/fixed/types.h"

/**
 * @brief Nonempty rectangle in display pixel coordinates.
 */
struct cnor_dev_display_region
{
    /**
     * @brief Left edge in pixels.
     */
    lh_uint32_t x;
    /**
     * @brief Top edge in pixels.
     */
    lh_uint32_t y;
    /**
     * @brief Width in pixels.
     */
    lh_uint32_t width;
    /**
     * @brief Height in pixels.
     */
    lh_uint32_t height;
};
/**
 * @brief Alias for the rectangular destination.
 */
typedef struct cnor_dev_display_region cnor_dev_display_region_t;

#endif /* CNOR_DEV_DISPLAY_REGION_H */
