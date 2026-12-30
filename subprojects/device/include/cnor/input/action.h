/**
 * @file
 * @brief Physical key transition.
 */
#ifndef CNOR_INPUT_ACTION_H
#define CNOR_INPUT_ACTION_H

/**
 * @brief Key transition reported by a device.
 */
enum cnor_input_action
{
    /**
     * @brief Key became pressed.
     */
    CNOR_KEY_PRESS = 1,
    /**
     * @brief Key became released.
     */
    CNOR_KEY_RELEASE,
    /**
     * @brief Optional repeat while held.
     */
    CNOR_KEY_REPEAT
};
/**
 * @brief Alias for a key transition.
 */
typedef enum cnor_input_action cnor_input_action_t;

#endif /* CNOR_INPUT_ACTION_H */
