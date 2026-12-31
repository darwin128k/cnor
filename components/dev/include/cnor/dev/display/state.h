/**
 * @file
 * @brief Borrowed binding to a display provider.
 */
#ifndef CNOR_DEV_DISPLAY_STATE_H
#define CNOR_DEV_DISPLAY_STATE_H

#include "cnor/dev/display/mode.h"
#include "cnor/dev/display/present.h"

/**
 * @brief Fixed mode and synchronous transport, immutable while in use.
 */
struct cnor_dev_display
{
    /**
     * @brief Accepted size and pixel encoding.
     */
    cnor_dev_display_mode_t mode;
    /**
     * @brief Required provider callback.
     */
    cnor_dev_display_present_fn_t present;
    /**
     * @brief Provider-owned state; may be null.
     */
    void *context;
};
/**
 * @brief Alias for a display provider binding.
 */
typedef struct cnor_dev_display cnor_dev_display_t;

#endif /* CNOR_DEV_DISPLAY_STATE_H */
