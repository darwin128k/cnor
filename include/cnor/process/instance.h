/**
 * @file
 * @brief Compose process execution, ownership and automatic terminal reclamation.
 */
#ifndef CNOR_PROCESS_INSTANCE_H
#define CNOR_PROCESS_INSTANCE_H
#include "cnor/process/instance/state.h"

/**
 * @brief Transfer loaded-page reclamation responsibility to one process instance.
 * @param[out] instance Writable inactive storage.
 * @param[in,out] pages Fully loaded private ownership set, no other owner.
 * @param[in] image Prepared descriptor produced by the loader.
 * @param[in] config Borrowed execution/reclamation bindings, copied on success.
 * @return true on valid setup; false leaves reclamation with the caller.
 *
 * Only register the initialized instance once. Do not modify its descriptor,
 * borrowed native storage or page set while it is live.
 */
bool
cnor_process_instance_init(cnor_process_instance_t *instance, cnor_process_pages_t *pages,
                           const cnor_process_image_t *image,
                           const cnor_process_instance_config_t *config);

/**
 * @brief Execute one interval and reclaim after exit, fault or backend failure.
 * @param[in,out] context Initialized managed instance.
 * @return Yielded, blocked, finished with all resources released, or error.
 *
 * The scheduler must serialize this operation and event transitions with IRQs
 * masked. On cleanup failure the instance is terminal; call reap to retry.
 */
cnor_task_result_t
cnor_process_instance_resume(void *context);

/**
 * @brief Retry reclamation for a terminal process without running it again.
 * @param[in,out] instance Finished managed instance.
 * @return true after all resources are returned, false if not terminal or cleanup fails.
 */
bool
cnor_process_instance_reap(cnor_process_instance_t *instance);

/**
 * @brief Inspect the recorded lifecycle outcome, exit code or fault.
 * @param[in] instance Initialized managed instance.
 * @return Borrowed read-only session, valid while the instance storage lives.
 */
const cnor_process_session_t *
cnor_process_instance_session(const cnor_process_instance_t *instance);
#endif
