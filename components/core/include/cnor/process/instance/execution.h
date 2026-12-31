/**
 * @file
 * @brief Alternative execution policies of one managed process.
 */
#ifndef CNOR_PROCESS_INSTANCE_EXECUTION_H
#define CNOR_PROCESS_INSTANCE_EXECUTION_H

#include "cnor/process/preempt.h"

/**
 * @brief Exactly one initialized execution binding.
 */
union cnor_process_execution
{
    /**
     * @brief Cooperative user intervals.
     */
    cnor_process_task_t cooperative;
    /**
     * @brief Timer-preemptible user intervals.
     */
    cnor_process_preempt_t preemptive;
};
/**
 * @brief Alias for exclusive execution storage.
 */
typedef union cnor_process_execution cnor_process_execution_t;

#endif /* CNOR_PROCESS_INSTANCE_EXECUTION_H */
