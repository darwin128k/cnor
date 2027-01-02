/**
 * @file lifecycle.h
 * @brief Combined lifetime proof using real callbacks in the staged native module.
 */
#ifndef CNOR_QEMU_MODULE_LIFECYCLE_H
#define CNOR_QEMU_MODULE_LIFECYCLE_H

#include "targets/qemu/module/native.h"
#include "targets/qemu/module/work.h"
#include "targets/qemu/module/lifecycle/unload.h"
#include "cnor/module/runtime.h"
#include "lh/core/bool.h"

/**
 * @brief Register four managed resources, test unload refusal and retire them.
 * Uses isolated logical IRQ, timer and scheduler fixtures; callback addresses
 * are from the independently staged, sealed native module.
 * @param[in,out] runtime Active module namespace with no external root leases.
 * @param[in] native Live executable image backend.
 * @param[in,out] work Trusted callback state installed by the image start.
 * @param[in] unload Required ordinary unload attempt reporting busy.
 * @param[in] cancel_pending Cancel the deadline and yielded task instead of completion.
 * @return true after ordered detachment and release of every root lease.
 */
lh_bool_t
cnor_qemu_module_lifecycle_probe(cnor_module_runtime_t *runtime,
                                 const cnor_qemu_module_native_t *native,
                                 cnor_qemu_module_work_t *work,
                                 cnor_qemu_module_lifecycle_unload_fn_t unload,
                                 lh_bool_t cancel_pending);

#endif /* CNOR_QEMU_MODULE_LIFECYCLE_H */
