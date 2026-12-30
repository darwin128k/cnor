/**
 * @file
 * @brief Caller-owned binding between a user process and the task scheduler.
 */
#ifndef CNOR_PROCESS_TASK_STATE_H
#define CNOR_PROCESS_TASK_STATE_H

#include "cnor/process.h"

/**
 * @brief Persistent process execution state used by a scheduler slot.
 */
struct cnor_process_task
{
    /**
     * @brief User session, including terminal outcome.
     */
    cnor_process_session_t session;
    /**
     * @brief Borrowed serialized address-space selector.
     */
    cnor_space_t *cpu;
    /**
     * @brief Borrowed immutable image and exclusive native continuation.
     */
    const cnor_process_image_t *image;
    /**
     * @brief Borrowed initialized syscall dispatcher.
     */
    cnor_syscall_t *calls;
    /**
     * @brief Native user-mode execution backend.
     */
    cnor_process_enter_fn_t enter;
};
/**
 * @brief Alias for process task binding.
 */
typedef struct cnor_process_task cnor_process_task_t;

#endif /* CNOR_PROCESS_TASK_STATE_H */
