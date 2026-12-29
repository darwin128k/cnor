/**
 * @file
 * @brief Portable cooperative controls provided to task code.
 */
#ifndef CNOR_TASK_CONTROL_H
#define CNOR_TASK_CONTROL_H
#include "cnor/task/yield.h"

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
};
/**
 * @brief Alias for task controls.
 */
typedef struct cnor_task_control cnor_task_control_t;
#endif
