/**
 * @file
 * @brief Physical key transition.
 */
#ifndef CNOR_DEV_INPUT_ACTION_H
#define CNOR_DEV_INPUT_ACTION_H

/**
 * @brief Key transition reported by a device.
 */
enum cnor_dev_input_action
{
    /**
     * @brief Key became pressed.
     */
    CNOR_DEV_INPUT_ACTION_PRESS = 1,
    /**
     * @brief Key became released.
     */
    CNOR_DEV_INPUT_ACTION_RELEASE,
    /**
     * @brief Optional repeat while held.
     */
    CNOR_DEV_INPUT_ACTION_REPEAT
};
/**
 * @brief Alias for a key transition.
 */
typedef enum cnor_dev_input_action cnor_dev_input_action_t;

#endif /* CNOR_DEV_INPUT_ACTION_H */
