/**
 * @file
 * @brief Scheduler-owned task status.
 */
#ifndef CNOR_TASK_STATUS_H
#define CNOR_TASK_STATUS_H

/**
 * @brief Lifecycle status of a registered cooperative task.
 */
enum cnor_task_status
{
    /**
     * @brief Task is runnable.
     */
    CNOR_TASK_READY = 0,
    /**
     * @brief Task is executing inside its resume operation.
     */
    CNOR_TASK_RUNNING,
    /**
     * @brief Task completed successfully.
     */
    CNOR_TASK_COMPLETE,
    /**
     * @brief Task ended in failure.
     */
    CNOR_TASK_FAILED,
    /**
     * @brief Task cannot run until a notification is delivered.
     */
    CNOR_TASK_WAITING,
    /**
     * @brief A suspended or ready task was explicitly cancelled.
     */
    CNOR_TASK_CANCELLED
};
/**
 * @brief Alias for scheduler-owned status.
 */
typedef enum cnor_task_status cnor_task_status_t;

#endif /* CNOR_TASK_STATUS_H */
