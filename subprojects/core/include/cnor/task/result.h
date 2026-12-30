/**
 * @file
 * @brief Outcome returned by a resumed cooperative task.
 */
#ifndef CNOR_TASK_RESULT_H
#define CNOR_TASK_RESULT_H

/**
 * @brief Outcome of one task execution interval.
 */
enum cnor_task_result
{
    /**
     * @brief Task suspended voluntarily or by its execution backend and can run again.
     */
    CNOR_TASK_YIELDED = 0,
    /**
     * @brief Task returned successfully and must not run again.
     */
    CNOR_TASK_FINISHED,
    /**
     * @brief Task failed and must not run again.
     */
    CNOR_TASK_ERROR,
    /**
     * @brief Task registered an event wait and suspended.
     */
    CNOR_TASK_BLOCKED
};
/**
 * @brief Alias for task execution outcome.
 */
typedef enum cnor_task_result cnor_task_result_t;

#endif /* CNOR_TASK_RESULT_H */
