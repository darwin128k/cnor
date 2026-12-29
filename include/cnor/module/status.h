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
enum cnor_status {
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
    CNOR_CAPACITY = -5
};
/**
 * @brief Alias for the named enumeration.
 */
typedef enum cnor_status cnor_status_t;

#endif
