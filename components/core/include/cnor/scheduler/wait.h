/**
 * @file
 * @brief Result of registering an event wait.
 */
#ifndef CNOR_SCHEDULER_WAIT_H
#define CNOR_SCHEDULER_WAIT_H

/**
 * @brief Whether a notification was available or suspension is required.
 */
enum cnor_scheduler_wait_result
{
    /**
     * @brief Invalid state; no wait was registered.
     */
    CNOR_WAIT_ERROR = 0,
    /**
     * @brief A pending notification was consumed immediately.
     */
    CNOR_WAIT_READY,
    /**
     * @brief The current task is waiting and must suspend before leaving the serialized region.
     */
    CNOR_WAIT_BLOCKED
};
/**
 * @brief Alias for wait registration outcome.
 */
typedef enum cnor_scheduler_wait_result cnor_scheduler_wait_result_t;

#endif /* CNOR_SCHEDULER_WAIT_H */
