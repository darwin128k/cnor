/**
 * @file
 * @brief Borrowed binding to a display provider.
 */
#ifndef CNOR_DISPLAY_STATE_H
#define CNOR_DISPLAY_STATE_H

#include "cnor/display/mode.h"
#include "cnor/display/present.h"

/**
 * @brief Fixed mode and synchronous transport, immutable while in use.
 */
struct cnor_display
{
    /**
     * @brief Accepted size and pixel encoding.
     */
    cnor_display_mode_t mode;
    /**
     * @brief Required provider callback.
     */
    cnor_display_present_fn_t present;
    /**
     * @brief Provider-owned state; may be null.
     */
    void *context;
};
/**
 * @brief Alias for a display provider binding.
 */
typedef struct cnor_display cnor_display_t;

#endif /* CNOR_DISPLAY_STATE_H */
