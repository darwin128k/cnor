/**
 * @file hardware.h
 * @brief Exclusive board timer and interrupt path for the native module proof.
 */
#ifndef CNOR_QEMU_MODULE_HARDWARE_H
#define CNOR_QEMU_MODULE_HARDWARE_H

#include "targets/qemu/module/native.h"
#include "targets/qemu/module/work.h"
#include "targets/qemu/module/lifecycle/unload.h"
#include "cnor/module/runtime.h"
#include "cnor/irq/dispatcher.h"
#include "cnor/timer.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @typedef cnor_qemu_module_idle_fn_t
 * @brief Wait for an actual interrupt, returning with CPU IRQs masked.
 */
typedef void (*cnor_qemu_module_idle_fn_t)(void);

/**
 * @brief Board-owned, exclusive interrupt and timer route.
 * The resident controller completion acknowledges the device and notifies
 * the supplied timer. The caller attaches the controller with IRQs masked,
 * and detaches it before releasing this state. No scheduler hook is installed.
 */
struct cnor_qemu_module_hardware
{
    /**
     * @brief Attached dispatcher with an initially vacant timer source.
     */
    cnor_irq_dispatcher_t *dispatcher;
    /**
     * @brief Initialized, inactive native timer.
     */
    cnor_timer_t *timer;
    /**
     * @brief Controller-local timer source.
     */
    lh_u32_t source;
    /**
     * @brief Periodic timer frequency in Hz.
     */
    lh_u32_t frequency;
    /**
     * @brief Board idle operation with interrupts masked on entry and return.
     */
    cnor_qemu_module_idle_fn_t idle;
};

/**
 * @typedef cnor_qemu_module_hardware_t
 * @brief Borrowed board hardware route for the isolated module smoke.
 */
typedef struct cnor_qemu_module_hardware cnor_qemu_module_hardware_t;

/**
 * @brief Exercise actual interrupts while staged callbacks hold module references.
 * @param[in] hardware Exclusive attached board route with IRQs masked.
 * @param[in,out] runtime Active module namespace with no external root leases.
 * @param[in] native Live executable image backend.
 * @param[in,out] work Trusted callback state installed by the loaded module.
 * @param[in] unload Ordinary busy unload probe.
 * @return true after real delivery and independent lease retirement;
 * the timer is stopped and the source is vacant.
 */
lh_bool_t
cnor_qemu_module_hardware_probe(const cnor_qemu_module_hardware_t *hardware,
                                cnor_module_runtime_t *runtime,
                                const cnor_qemu_module_native_t *native,
                                cnor_qemu_module_work_t *work,
                                cnor_qemu_module_lifecycle_unload_fn_t unload);

/**
 * @brief Prove later actual IRQs reach only resident code after image release.
 * @param[in] hardware Exclusive attached board route with IRQs masked.
 * @param[in] work Retired module callback state, still readable by the fixture.
 * @return true on repeated resident delivery without any late module callback.
 */
lh_bool_t
cnor_qemu_module_hardware_retired(const cnor_qemu_module_hardware_t *hardware,
                                  const cnor_qemu_module_work_t *work);

#endif /* CNOR_QEMU_MODULE_HARDWARE_H */
