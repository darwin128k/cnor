/**
 * @file timer.h
 * @brief Optional module lifetime pin for periodic timer listeners.
 */
#ifndef CNOR_MODULE_TIMER_H
#define CNOR_MODULE_TIMER_H

#include "cnor/module/runtime.h"
#include "cnor/service/lease.h"
#include "cnor/timer/state.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Stable module-owned timer registration managed by resident code.
 * Never copy or move it while it owns a timer registration or pending lease.
 */
struct cnor_module_timer
{
    /**
     * @brief Exact identity while a lease is owned.
     */
    struct cnor_module_timer *self;
    /**
     * @brief Borrowed serialized runtime that owns the module.
     */
    cnor_module_runtime_t *runtime;
    /**
     * @brief Stable active module lease.
     */
    cnor_service_lease_t lease;
    /**
     * @brief Borrowed timer kept live until detach.
     */
    cnor_timer_t *timer;
    /**
     * @brief Borrowed module-owned listener.
     */
    cnor_timer_listener_fn_t listener;
    /**
     * @brief Borrowed module listener context.
     */
    void *context;
    /**
     * @brief True while the resident listener is registered.
     */
    lh_bool_t registered;
    /**
     * @brief True during a listener or backend lifecycle call.
     */
    lh_bool_t busy;
};

/**
 * @typedef cnor_module_timer_t
 * @brief One stable lifetime-pinned timer registration.
 */
typedef struct cnor_module_timer cnor_module_timer_t;

/**
 * @brief Pin an active module before installing its periodic timer listener.
 * Resident management code masks deliveries and serializes runtime and timer
 * operations, including backend calls. The backend must not reenter timer
 * mutation and must stay live throughout the registration. The listener and
 * its context belong to, or are kept live by, the pinned module.
 * Do not use the raw timer mutation API for this managed timer.
 * @param[in,out] binding Stable zero-initialized or fully released storage.
 * @param[in,out] runtime Initialized runtime namespace.
 * @param[in] module Identity of the already active owner.
 * @param[in,out] timer Initialized inactive timer.
 * @param[in] frequency_hz Requested nonzero frequency in hertz.
 * @param[in] listener Trusted module callback.
 * @param[in,out] context Borrowed callback state, possibly null.
 * @return CNOR_OK on success; CNOR_INVALID for invalid inputs,
 * CNOR_BUSY for an occupied timer or binding, CNOR_DEPENDENCY for
 * an unavailable module, CNOR_START_FAILED for backend programming failure.
 * CNOR_RELEASE_FAILED retains the provisional lease for a stop retry.
 */
cnor_status_t
cnor_module_timer_start(cnor_module_timer_t *binding, cnor_module_runtime_t *runtime,
                        lh_u32_t module, cnor_timer_t *timer, lh_u32_t frequency_hz,
                        cnor_timer_listener_fn_t listener, void *context);

/**
 * @brief Stop the exact registered listener before releasing the module lease.
 * Caller masks and drains deliveries, serializes operations and calls from
 * resident management context, never from a listener. The guard prevents
 * reentrant managed stop; it is not hardware masking or SMP synchronization.
 * A failed lease release is retryable without stopping the timer again.
 * @param[in,out] binding Stable owned or already released binding.
 * @return CNOR_OK after full detach; CNOR_BUSY during a callback or backend
 * operation; CNOR_INVALID on inconsistent ownership, retaining the lease;
 * CNOR_RELEASE_FAILED when the detached lease could not be released.
 */
cnor_status_t
cnor_module_timer_stop(cnor_module_timer_t *binding);

#endif /* CNOR_MODULE_TIMER_H */
