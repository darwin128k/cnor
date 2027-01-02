/**
 * @file task.h
 * @brief Native stackful module task lifetime proof.
 */
#ifndef CNOR_QEMU_MODULE_TASK_H
#define CNOR_QEMU_MODULE_TASK_H

#include "targets/qemu/module/task/work.h"
#include "targets/qemu/module/native.h"
#include "targets/qemu/module/lifecycle/unload.h"
#include "cnor/module/runtime.h"
#include "lh/core/bool.h"

/**
 * @brief Run and retire a separately loaded task on its own native stack.
 * @param[in,out] runtime Active module namespace with no external root leases.
 * @param[in] native Live executable image backend.
 * @param[in,out] work Trusted callback observations.
 * @param[in] unload Ordinary busy unload probe.
 * @param[in] cancel_pending Cancel the suspended continuation instead of finishing it.
 * @return true if the lease pins the code until the native continuation is retired.
 * The caller runs with CPU interrupts masked and no other task active.
 */
lh_bool_t
cnor_qemu_module_task_probe(cnor_module_runtime_t *runtime, const cnor_qemu_module_native_t *native,
                            cnor_qemu_module_task_work_t *work,
                            cnor_qemu_module_lifecycle_unload_fn_t unload,
                            lh_bool_t cancel_pending);

#endif /* CNOR_QEMU_MODULE_TASK_H */
