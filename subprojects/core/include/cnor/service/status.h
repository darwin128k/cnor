/**
 * @file
 * @brief Service publication and acquisition outcomes.
 */
#ifndef CNOR_SERVICE_STATUS_H
#define CNOR_SERVICE_STATUS_H

/**
 * @brief Explicit service registry operation status.
 */
enum cnor_service_status
{
    /**
     * @brief Operation succeeded.
     */
    CNOR_SERVICE_OK = 0,
    /**
     * @brief Malformed input or invalid instance state.
     */
    CNOR_SERVICE_INVALID,
    /**
     * @brief Duplicate service identity.
     */
    CNOR_SERVICE_DUPLICATE,
    /**
     * @brief Parent or dependency is not published.
     */
    CNOR_SERVICE_DEPENDENCY,
    /**
     * @brief Caller-owned registry storage is full.
     */
    CNOR_SERVICE_CAPACITY,
    /**
     * @brief Service has dependents or live leases.
     */
    CNOR_SERVICE_BUSY,
    /**
     * @brief Service ID does not exist.
     */
    CNOR_SERVICE_NOT_FOUND,
    /**
     * @brief Requested exact capability is not advertised.
     */
    CNOR_SERVICE_NO_CAPABILITY
};
/**
 * @brief Alias for a service operation outcome.
 */
typedef enum cnor_service_status cnor_service_status_t;

#endif /* CNOR_SERVICE_STATUS_H */
