/**
 * @file
 * @brief Explicit policy result for a synchronous exception.
 */
#ifndef CNOR_EXCEPTION_ACTION_H
#define CNOR_EXCEPTION_ACTION_H

/**
 * @brief Action requested of the architecture adapter.
 */
enum cnor_exception_action
{
    /**
     * @brief Stop execution; never return to an unhandled fault.
     */
    CNOR_EXCEPTION_STOP = 0,
    /**
     * @brief Resume using the saved native continuation, after the policy resolved the fault.
     */
    CNOR_EXCEPTION_RESUME
};
/**
 * @brief Alias for exception disposition.
 */
typedef enum cnor_exception_action cnor_exception_action_t;

#endif /* CNOR_EXCEPTION_ACTION_H */
