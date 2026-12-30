/**
 * @file
 * @brief Execution backend boundary seen by the scheduler.
 */
#ifndef CNOR_TASK_RESUME_H
#define CNOR_TASK_RESUME_H

#include "cnor/task/result.h"

/**
 * @brief Resume one task until it is suspended, finishes or fails.
 * @param[in,out] context Borrowed task backend state.
 * @return Outcome of the execution interval.
 *
 * The backend owns any register and stack switching. The portable scheduler
 * does not assume the callback uses a particular CPU or execution strategy.
 */
typedef cnor_task_result_t (*cnor_task_resume_fn_t)(void *context);

#endif /* CNOR_TASK_RESUME_H */
