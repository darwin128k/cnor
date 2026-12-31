/**
 * @file
 * @brief Outcome of a single cooperative scheduling decision.
 */
#ifndef CNOR_SCHEDULER_RESULT_H
#define CNOR_SCHEDULER_RESULT_H

/**
 * @brief Result of one scheduler step.
 */
enum cnor_scheduler_result
{
    /**
     * @brief No runnable or waiting task remains.
     */
    CNOR_SCHEDULER_IDLE = 0,
    /**
     * @brief One task yielded, blocked or completed.
     */
    CNOR_SCHEDULER_PROGRESS,
    /**
     * @brief Invalid state, nested execution or a task failure.
     */
    CNOR_SCHEDULER_FAILURE,
    /**
     * @brief No ready tasks, but at least one task awaits an event.
     */
    CNOR_SCHEDULER_WAITING
};
/**
 * @brief Alias for a scheduler step result.
 */
typedef enum cnor_scheduler_result cnor_scheduler_result_t;

#endif /* CNOR_SCHEDULER_RESULT_H */
