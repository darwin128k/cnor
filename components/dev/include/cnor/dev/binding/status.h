/**
 * @file
 * @brief Binding and teardown operation outcomes.
 */
#ifndef CNOR_DEV_BINDING_STATUS_H
#define CNOR_DEV_BINDING_STATUS_H

/**
 * @brief Explicit outcome of a device binding operation.
 */
enum cnor_dev_binding_status
{
    /**
     * @brief Binding or teardown completed successfully.
     */
    CNOR_DEV_BINDING_OK = 0,
    /**
     * @brief Malformed inputs.
     */
    CNOR_DEV_BINDING_INVALID,
    /**
     * @brief No listed driver supports this device.
     */
    CNOR_DEV_BINDING_NO_MATCH,
    /**
     * @brief Multiple drivers match the same best compatibility rank.
     */
    CNOR_DEV_BINDING_AMBIGUOUS,
    /**
     * @brief Binding already occupied or callback executing.
     */
    CNOR_DEV_BINDING_BUSY,
    /**
     * @brief Driver activation failed after rolling back.
     */
    CNOR_DEV_BINDING_PROBE_FAILED,
    /**
     * @brief Driver teardown failed; ownership remains until retry.
     */
    CNOR_DEV_BINDING_REMOVE_FAILED
};
/**
 * @brief Alias for a binding outcome.
 */
typedef enum cnor_dev_binding_status cnor_dev_binding_status_t;

#endif /* CNOR_DEV_BINDING_STATUS_H */
