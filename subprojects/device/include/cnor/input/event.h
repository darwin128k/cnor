/**
 * @file
 * @brief Normalized input event independent of any UI engine.
 */
#ifndef CNOR_INPUT_EVENT_H
#define CNOR_INPUT_EVENT_H

#include "cnor/input/key.h"
#include "cnor/input/action.h"

/**
 * @brief A physical key transition from one input device.
 */
struct cnor_input_event
{
    /**
     * @brief Normalized key.
     */
    cnor_input_key_t key;
    /**
     * @brief Reported transition.
     */
    cnor_input_action_t action;
};
/**
 * @brief Alias for a normalized input event.
 */
typedef struct cnor_input_event cnor_input_event_t;

#endif /* CNOR_INPUT_EVENT_H */
