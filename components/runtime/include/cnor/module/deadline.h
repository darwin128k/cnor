/**
 * @file deadline.h
 * @brief Optional module lifetime pin for one-shot logical deadline callbacks.
 */
#ifndef CNOR_MODULE_DEADLINE_H
#define CNOR_MODULE_DEADLINE_H

#include "cnor/module/runtime.h"
#include "cnor/service/lease.h"
#include "cnor/time/deadline/queue.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Stable module-owned deadline registration managed by resident code.
 * Never copy or move it while it owns a registration or pending lease.
 */
struct cnor_module_deadline
{
    /**
     * @brief Exact identity while a lease is owned.
     */
    struct cnor_module_deadline *self;
    /**
     * @brief Borrowed serialized runtime that owns the module.
     */
    cnor_module_runtime_t *runtime;
    /**
     * @brief Stable active module lease.
     */
    cnor_service_lease_t lease;
    /**
     * @brief Borrowed queue kept live until detach.
     */
    cnor_deadline_queue_t *queue;
    /**
     * @brief Borrowed module-owned expiration callback.
     */
    cnor_deadline_handler_fn_t handler;
    /**
     * @brief Borrowed module callback context.
     */
    void *context;
    /**
     * @brief True until the one-shot registration is delivered or cancelled.
     */
    lh_bool_t registered;
    /**
     * @brief True while the module callback is executing.
     */
    lh_bool_t running;
};

/**
 * @typedef cnor_module_deadline_t
 * @brief One stable lifetime-pinned deadline registration.
 */
typedef struct cnor_module_deadline cnor_module_deadline_t;

/**
 * @brief Pin an active module before registering its one-shot deadline.
 * Resident management code serializes runtime and queue operations,
 * including expiration dispatch and interrupts. The callback and context
 * belong to, or are kept live by, the pinned module.
 * Use this binding to cancel, not the raw queue mutation API.
 * Successful delivery clears the registration and releases the lease only
 * after the callback returns. If release fails, cancel retries it.
 * @param[in,out] binding Stable zero-initialized or fully released storage.
 * @param[in,out] runtime Initialized runtime namespace.
 * @param[in] module Identity of the already active owner.
 * @param[in,out] queue Initialized serialized deadline queue.
 * @param[in] delay Positive relative delay in logical ticks.
 * @param[in] handler Trusted module callback.
 * @param[in,out] context Borrowed callback state, possibly null.
 * @return CNOR_OK on success; CNOR_INVALID for invalid inputs,
 * CNOR_BUSY for an occupied binding or dispatching queue,
 * CNOR_DEPENDENCY for an unavailable module, CNOR_START_FAILED
 * if the queue cannot register the callback (full storage or overflow).
 * CNOR_RELEASE_FAILED retains the provisional lease for a cancel retry.
 */
cnor_status_t
cnor_module_deadline_schedule(cnor_module_deadline_t *binding, cnor_module_runtime_t *runtime,
                              lh_u32_t module, cnor_deadline_queue_t *queue, lh_u64_t delay,
                              cnor_deadline_handler_fn_t handler, void *context);

/**
 * @brief Cancel the exact deadline or retry releasing a detached lease.
 * Caller masks and drains dispatch, serializes operations and calls from
 * resident management context, never from a deadline callback.
 * An unexpected registration mismatch retains the lease.
 * @param[in,out] binding Stable owned or already released binding.
 * @return CNOR_OK after full detach; CNOR_BUSY during callback or queue
 * dispatch; CNOR_INVALID on inconsistent ownership; CNOR_RELEASE_FAILED
 * if the detached lease could not be released.
 */
cnor_status_t
cnor_module_deadline_cancel(cnor_module_deadline_t *binding);

#endif /* CNOR_MODULE_DEADLINE_H */
