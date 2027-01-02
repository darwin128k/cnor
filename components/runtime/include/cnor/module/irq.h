/**
 * @file irq.h
 * @brief Optional module lifetime pin for interrupt callbacks.
 */
#ifndef CNOR_MODULE_IRQ_H
#define CNOR_MODULE_IRQ_H

#include "cnor/irq/dispatcher.h"
#include "cnor/module/runtime.h"
#include "cnor/service/lease.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Stable module-owned IRQ registration, managed by resident code.
 * The registration stores a lifetime lease until its callback is detached.
 * Never copy or move it while it owns a registration or pending lease.
 */
struct cnor_module_irq
{
    /**
     * @brief Exact identity while a lease is owned.
     */
    struct cnor_module_irq *self;
    /**
     * @brief Borrowed serialized runtime that owns the module.
     */
    cnor_module_runtime_t *runtime;
    /**
     * @brief Stable active module lease.
     */
    cnor_service_lease_t lease;
    /**
     * @brief Borrowed controller-local dispatcher.
     */
    cnor_irq_dispatcher_t *dispatcher;
    /**
     * @brief Local interrupt source number.
     */
    lh_u32_t source;
    /**
     * @brief Borrowed module-owned callback.
     */
    cnor_irq_handler_fn_t handler;
    /**
     * @brief Borrowed module callback context.
     */
    void *context;
    /**
     * @brief True while the resident trampoline is registered.
     */
    lh_bool_t registered;
    /**
     * @brief True during a callback on a serialized dispatcher.
     */
    lh_bool_t running;
};

/**
 * @typedef cnor_module_irq_t
 * @brief One stable lifetime-pinned interrupt registration.
 */
typedef struct cnor_module_irq cnor_module_irq_t;

/**
 * @brief Pin an active module before exposing its handler to the dispatcher.
 * The caller masks deliveries and serializes runtime and dispatcher operations.
 * Register from resident management code after successful module activation.
 * The handler and its context must belong to, or be kept live by, the pinned
 * module. Do not use the raw IRQ bind/unbind API for this managed registration.
 * No allocation or architecture-specific interrupt manipulation occurs.
 * @param[in,out] binding Stable zero-initialized or fully released storage.
 * @param[in,out] runtime Initialized runtime namespace.
 * @param[in] module Identity of the already active owner.
 * @param[in,out] dispatcher Initialized dispatcher kept live through detach.
 * @param[in] source Controller-local source identifier.
 * @param[in] handler Trusted module callback.
 * @param[in,out] context Borrowed callback state, possibly null.
 * @return CNOR_OK on success; CNOR_DEPENDENCY if the active module cannot be pinned;
 * CNOR_BUSY if the registration is occupied or cannot be installed; CNOR_INVALID
 * for invalid arguments.
 * CNOR_RELEASE_FAILED retains the lease for a later detach retry.
 */
cnor_status_t
cnor_module_irq_bind(cnor_module_irq_t *binding, cnor_module_runtime_t *runtime, lh_u32_t module,
                     cnor_irq_dispatcher_t *dispatcher, lh_u32_t source,
                     cnor_irq_handler_fn_t handler, void *context);

/**
 * @brief Remove the exact handler before releasing the corresponding module lease.
 * Caller masks deliveries and drains in-flight interrupts before detaching from
 * resident management context. Do not detach from an interrupt callback.
 * The running guard rejects reentrant detach on a serialized dispatcher; it
 * does not synchronize multiple CPUs or provide a hardware masking operation.
 * Lease release failure retains the binding for a retry without a live handler.
 * @param[in,out] binding Stable owned or already released binding.
 * @return CNOR_OK after full detach; CNOR_BUSY while executing;
 * CNOR_INVALID if ownership is inconsistent, without releasing any lease;
 * CNOR_RELEASE_FAILED if the detached lease could not be released.
 */
cnor_status_t
cnor_module_irq_unbind(cnor_module_irq_t *binding);

#endif /* CNOR_MODULE_IRQ_H */
