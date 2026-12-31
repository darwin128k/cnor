/**
 * @file
 * @brief Input polling outcome.
 */
#ifndef CNOR_DEV_INPUT_STATUS_H
#define CNOR_DEV_INPUT_STATUS_H

/**
 * @brief Result of reading an event from an input queue.
 */
enum cnor_dev_input_status
{
    /**
     * @brief No event is available.
     */
    CNOR_DEV_INPUT_EMPTY = 0,
    /**
     * @brief One event was delivered.
     */
    CNOR_DEV_INPUT_EVENT,
    /**
     * @brief Events were lost; the consumer must discard held-key state.
     */
    CNOR_DEV_INPUT_LOST,
    /**
     * @brief Missing or invalid queue or output.
     */
    CNOR_DEV_INPUT_INVALID
};
/**
 * @brief Alias for a polling outcome.
 */
typedef enum cnor_dev_input_status cnor_dev_input_status_t;

#endif /* CNOR_DEV_INPUT_STATUS_H */
