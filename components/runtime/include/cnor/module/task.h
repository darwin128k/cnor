/**
 * @file task.h
 * @brief Optional module lifetime pin for scheduler task registrations.
 */
#ifndef CNOR_MODULE_TASK_H
#define CNOR_MODULE_TASK_H

#include "cnor/module/runtime.h"
#include "cnor/service/lease.h"
#include "cnor/scheduler/state.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Stable module-owned task registration managed by resident code.
 * The lease outlives scheduler detachment so the caller can retire the
 * suspended backend context without permitting module unload.
 * Never copy or move it while it owns a registration or pending lease.
 */
struct cnor_module_task
{
    /**
     * @brief Exact identity while a lease is owned.
     */
    struct cnor_module_task *self;
    /**
     * @brief Borrowed serialized runtime that owns the module.
     */
    cnor_module_runtime_t *runtime;
    /**
     * @brief Stable active module lease.
     */
    cnor_service_lease_t lease;
    /**
     * @brief Borrowed scheduler until exact detachment.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Borrowed execution callback until exact detachment.
     */
    cnor_task_resume_fn_t resume;
    /**
     * @brief Borrowed execution context until exact detachment.
     */
    void *context;
    /**
     * @brief True while the scheduler owns the exact registration.
     */
    lh_bool_t registered;
};

/**
 * @typedef cnor_module_task_t
 * @brief One stable lifetime-pinned task registration.
 */
typedef struct cnor_module_task cnor_module_task_t;

/**
 * @brief Pin an active module before registering its prepared task.
 * The scheduler invokes the original resume callback; no new execution
 * backend, trampoline or scheduler state is required.
 * Caller keeps preparation live until registration, using a separate
 * lease if needed, and serializes runtime and scheduler access,
 * including interrupts. Do not separately register, resume or remove
 * this managed task through raw APIs. The callback and context belong
 * to, or are kept live by, the pinned module.
 * @param[in,out] binding Stable zero-initialized or fully released storage.
 * @param[in,out] runtime Initialized runtime namespace.
 * @param[in] module Identity of the already active owner.
 * @param[in,out] scheduler Initialized scheduler between intervals.
 * @param[in] resume Required task execution operation.
 * @param[in,out] context Borrowed prepared task state, possibly null.
 * @return CNOR_OK on success; CNOR_INVALID for invalid inputs,
 * CNOR_BUSY for an occupied binding, busy scheduler, duplicate or full
 * storage; CNOR_DEPENDENCY for an unavailable module.
 * CNOR_RELEASE_FAILED retains the provisional lease for release retry.
 */
cnor_status_t
cnor_module_task_add(cnor_module_task_t *binding, cnor_module_runtime_t *runtime, lh_u32_t module,
                     cnor_scheduler_t *scheduler, cnor_task_resume_fn_t resume, void *context);

/**
 * @brief Remove an exact terminal task registration, retaining the module lease.
 * Caller executes from resident management context between intervals.
 * No suspended task is made terminal by this operation. After successful
 * detach, retire the task backend and owned notifications before release.
 * @param[in,out] binding Stable owned or already detached binding.
 * @return CNOR_OK after detach, CNOR_BUSY if removal is not permitted
 * (including an unexpected missing registration), CNOR_INVALID for invalid
 * ownership. Failure retains the lease and does not remove other tasks.
 */
cnor_status_t
cnor_module_task_detach(cnor_module_task_t *binding);

/**
 * @brief Cancel and detach an exact task registration, retaining the module lease.
 * Terminal registrations are detached directly. Ready or waiting tasks are
 * cancelled only between scheduler intervals, then removed. The caller
 * must permanently retire any suspended continuation and owned resources
 * before releasing the binding. Running tasks cannot be cancelled here.
 * @param[in,out] binding Stable owned or already detached binding.
 * @return CNOR_OK after detach, CNOR_BUSY if cancellation or removal
 * is not permitted, CNOR_INVALID for invalid ownership.
 */
cnor_status_t
cnor_module_task_cancel(cnor_module_task_t *binding);

/**
 * @brief Release the lease only after detachment and caller-owned cleanup.
 * The caller must guarantee that the old task context cannot resume and its
 * module-owned resources and other references have been retired or are
 * independently pinned. This operation does not destroy task state,
 * free stack memory, or cancel external notifications.
 * @param[in,out] binding Stable detached or already released binding.
 * @return CNOR_OK after release, CNOR_BUSY for an attached task,
 * CNOR_INVALID for invalid ownership, CNOR_RELEASE_FAILED for retry.
 */
cnor_status_t
cnor_module_task_release(cnor_module_task_t *binding);

#endif /* CNOR_MODULE_TASK_H */
