/**
 * @file
 * @brief Module lifecycle status values.
 *
 * Errors are explicit and returned to the caller.
 */

#ifndef CNOR_MODULE_STATUS_H
#define CNOR_MODULE_STATUS_H

/**
 * @brief Module lifecycle status values.
 * Errors are explicit and returned to the caller.
 */
enum cnor_status
{
    /**
     * @brief Operation completed successfully.
     */
    CNOR_OK = 0,
    /**
     * @brief Malformed contract or invalid state.
     */
    CNOR_INVALID = -1,
    /**
     * @brief Duplicate module identifier.
     */
    CNOR_DUPLICATE = -2,
    /**
     * @brief Missing requirement or dependency cycle.
     */
    CNOR_DEPENDENCY = -3,
    /**
     * @brief Module start callback failed.
     */
    CNOR_START_FAILED = -4,
    /**
     * @brief Insufficient caller-provided session storage.
     */
    CNOR_CAPACITY = -5,
    /**
     * @brief Module has dependencies, live leases, or an active lifecycle operation.
     */
    CNOR_BUSY = -6,
    /**
     * @brief Native module image could not be staged.
     */
    CNOR_LOAD_FAILED = -7,
    /**
     * @brief Native image release failed; ownership is retained for retry.
     */
    CNOR_RELEASE_FAILED = -8,
    /**
     * @brief Signed envelope is malformed or fails the trusted authentication policy.
     */
    CNOR_AUTH_FAILED = -9
};
/**
 * @brief Alias for the named enumeration.
 */
typedef enum cnor_status cnor_status_t;

#endif /* CNOR_MODULE_STATUS_H */
