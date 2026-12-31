/**
 * @file
 * @brief Optional display output, without drawing or window-system policy.
 */
#ifndef CNOR_DISPLAY_H
#define CNOR_DISPLAY_H

#include "cnor/display/state.h"
#include "cnor/types/boolean.h"

/**
 * @brief Validate a rectangular pixel update before calling its provider.
 * The caller serializes access and keeps the image readable during the call.
 * No drawing, allocation, format conversion or asynchronous borrowing occurs.
 * @param[in] display Fixed display binding; null means absent.
 * @param[in] region Requested nonempty destination within the mode.
 * @param[in] image Readable source rows with matching encoding.
 * @return true on successful provider transfer, false on invalid input,
 * absent provider or transfer failure. Invalid requests never call the provider.
 */
cnor_bool_t
cnor_display_present(const cnor_display_t *display, const cnor_display_region_t *region,
                     const cnor_display_image_t *image);

#endif /* CNOR_DISPLAY_H */
