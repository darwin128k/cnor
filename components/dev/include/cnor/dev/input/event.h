/**
 * @file
 * @brief Normalized input event independent of any UI engine.
 */
#ifndef CNOR_DEV_INPUT_EVENT_H
#define CNOR_DEV_INPUT_EVENT_H

#include "cnor/dev/input/key.h"
#include "cnor/dev/input/action.h"

/**
 * @brief A physical key transition from one input device.
 */
struct cnor_dev_input_event
{
    /**
     * @brief Normalized key.
     */
    cnor_dev_input_key_t key;
    /**
     * @brief Reported transition.
     */
    cnor_dev_input_action_t action;
};
/**
 * @brief Alias for a normalized input event.
 */
typedef struct cnor_dev_input_event cnor_dev_input_event_t;

#endif /* CNOR_DEV_INPUT_EVENT_H */
