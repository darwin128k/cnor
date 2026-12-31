/**
 * @file
 * @brief Trusted execution and reclamation policy for a managed process.
 */
#ifndef CNOR_PROCESS_INSTANCE_CONFIG_H
#define CNOR_PROCESS_INSTANCE_CONFIG_H

#include "cnor/process/instance/reclaim.h"
#include "cnor/process/instance/detach.h"
#include "cnor/process.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Borrowed execution bindings.
 */
struct cnor_process_instance_config
{
    /**
     * @brief Initialized serialized CPU address-space selector.
     */
    cnor_space_t *cpu;
    /**
     * @brief Initialized syscall dispatcher.
     */
    cnor_syscall_t *calls;
    /**
     * @brief Native user context backend.
     */
    cnor_process_enter_fn_t enter;
    /**
     * @brief Timer notifications per slice; zero selects cooperative execution.
     */
    lh_u32_t ticks;
    /**
     * @brief Optional release of native storage; NULL means externally borrowed.
     */
    cnor_process_reclaim_fn_t reclaim;
    /**
     * @brief Borrowed reclamation state.
     */
    void *context;
    /**
     * @brief Optional terminal notification and external-reference detach operation.
     */
    cnor_process_detach_fn_t detach;
};
/**
 * @brief Alias for trusted instance configuration.
 */
typedef struct cnor_process_instance_config cnor_process_instance_config_t;

#endif /* CNOR_PROCESS_INSTANCE_CONFIG_H */
