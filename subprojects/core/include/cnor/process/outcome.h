/**
 * @file
 * @brief User execution completion status.
 */
#ifndef CNOR_PROCESS_OUTCOME_H
#define CNOR_PROCESS_OUTCOME_H

/**
 * @brief Lifecycle result of one user execution session.
 */
enum cnor_process_outcome
{
    /**
     * @brief No user execution has started.
     */
    CNOR_PROCESS_IDLE = 0,
    /**
     * @brief User execution is in progress.
     */
    CNOR_PROCESS_RUNNING,
    /**
     * @brief User code explicitly called a kernel exit operation.
     */
    CNOR_PROCESS_EXITED,
    /**
     * @brief Native protection or translation fault terminated the user session.
     */
    CNOR_PROCESS_FAULTED,
    /**
     * @brief Native continuation is saved and may be resumed.
     */
    CNOR_PROCESS_SUSPENDED,
    /**
     * @brief Continuation is saved after registering an event wait.
     */
    CNOR_PROCESS_BLOCKED,
    /**
     * @brief Inactive continuation was explicitly cancelled and cannot resume.
     */
    CNOR_PROCESS_CANCELLED
};
/**
 * @brief Alias for user execution outcome.
 */
typedef enum cnor_process_outcome cnor_process_outcome_t;

#endif /* CNOR_PROCESS_OUTCOME_H */
