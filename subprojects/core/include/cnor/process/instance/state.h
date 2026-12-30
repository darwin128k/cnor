/**
 * @file
 * @brief Managed process state and ownership of its loaded pages.
 */
#ifndef CNOR_PROCESS_INSTANCE_STATE_H
#define CNOR_PROCESS_INSTANCE_STATE_H

#include "cnor/process/instance/config.h"
#include "cnor/process/instance/execution.h"
#include "cnor/process/pages.h"
#include "cnor/scheduler/state.h"
#include "cnor/types/boolean.h"

/**
 * @brief One loaded process, its execution binding and reclamation status.
 */
struct cnor_process_instance
{
    /**
     * @brief Private image descriptor; borrowed pointers live until reclamation.
     */
    cnor_process_image_t image;
    /**
     * @brief Owned private page-set responsibility; record storage is borrowed.
     */
    cnor_process_pages_t *pages;
    /**
     * @brief Trusted execution and release configuration.
     */
    cnor_process_instance_config_t config;
    /**
     * @brief Selected native execution policy.
     */
    cnor_process_execution_t execution;
    /**
     * @brief No further execution intervals are permitted.
     */
    cnor_bool_t finished;
    /**
     * @brief Borrowed scheduler registration, NULL when not registered.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief External notification references have been detached.
     */
    cnor_bool_t detached;
    /**
     * @brief All private resources have been returned.
     */
    cnor_bool_t reaped;
};
/**
 * @brief Alias for managed process storage.
 */
typedef struct cnor_process_instance cnor_process_instance_t;

#endif /* CNOR_PROCESS_INSTANCE_STATE_H */
