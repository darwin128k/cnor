/**
 * @file
 * @brief Portable cooperative controls provided to task code.
 */
#ifndef CNOR_TASK_CONTROL_H
#define CNOR_TASK_CONTROL_H

#include "cnor/task/yield.h"
#include "cnor/task/wait.h"
#include "cnor/task/signal.h"

/**
 * @brief Borrowed control for the currently executing task.
 */
struct cnor_task_control
{
    /**
     * @brief Voluntary suspension callback.
     */
    cnor_task_yield_fn_t yield;
    /**
     * @brief Borrowed backend context.
     */
    void *context;
    /**
     * @brief Optional event wait operation; NULL when unsupported.
     */
    cnor_task_wait_fn_t wait;
    /**
     * @brief Optional event signal operation; NULL when unsupported.
     */
    cnor_task_signal_fn_t signal;
};
/**
 * @brief Alias for task controls.
 */
typedef struct cnor_task_control cnor_task_control_t;

#endif /* CNOR_TASK_CONTROL_H */
