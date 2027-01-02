/**
 * @file task.c
 * @brief Prove module references survive a real native stack suspension and retirement.
 */
#include "targets/qemu/module/task.h"
#include "targets/qemu/module/task/native.h"
#include "targets/qemu/module/contracts.h"
#include "targets/qemu/stack.h"
#include "cnor/module/task.h"
#include "cnor/task/stack.h"
#include "cnor/scheduler.h"
#include "cnor/service.h"
#include "lh/core/memory.h"
/**
 * @def CNOR_QEMU_MODULE_TASK_STACK_BYTES
 * @brief Private stack size in bytes, including its low canary.
 */
#ifndef CNOR_QEMU_MODULE_TASK_STACK_BYTES
#    define CNOR_QEMU_MODULE_TASK_STACK_BYTES 4096u
#endif /* CNOR_QEMU_MODULE_TASK_STACK_BYTES */

/**
 * @brief Check the module stays pinned and its entry remains in the staged image.
 * @param[in] runtime Borrowed active module namespace.
 * @param[in] native Borrowed executable backend.
 * @param[in] work Native entry and observations.
 * @param[in] unload Ordinary busy unload probe.
 * @return true while exactly one lease prevents unload.
 */
static lh_bool_t
pinned(const cnor_module_runtime_t *runtime, const cnor_qemu_module_native_t *native,
       const cnor_qemu_module_task_work_t *work, cnor_qemu_module_lifecycle_unload_fn_t unload)
{
    return cnor_service_ref_count(&runtime->registry, CNOR_QEMU_MODULE_DYNAMIC_ID) == 1u &&
           unload() && cnor_qemu_module_contains(native, (lh_uaddr_t)work->entry);
}

lh_bool_t
cnor_qemu_module_task_probe(cnor_module_runtime_t *runtime, const cnor_qemu_module_native_t *native,
                            cnor_qemu_module_task_work_t *work,
                            cnor_qemu_module_lifecycle_unload_fn_t unload, lh_bool_t cancel_pending)
{
    /* The isolated identity space maps the kernel image, including this private stack. */
    static _Alignas(CNOR_QEMU_MODULE_TASK_STACK_BYTES)
        lh_u32_t stack[CNOR_QEMU_MODULE_TASK_STACK_BYTES / sizeof(lh_u32_t)];
    static cnor_stack_task_t task;
    static cnor_module_task_t binding;
    static cnor_scheduler_t scheduler;
    static cnor_task_slot_t slot;
    const cnor_qemu_module_task_native_t *context = cnor_qemu_module_task_native();
    if (!runtime || !native || !work || !work->entry || !unload || binding.self ||
        cnor_service_ref_count(&runtime->registry, CNOR_QEMU_MODULE_DYNAMIC_ID) ||
        !cnor_qemu_module_contains(native, (lh_uaddr_t)work->entry))
    {
        return lh_bool_false;
    }
    stack[0] = CNOR_QEMU_TASK_GUARD;
    work->intervals = 0;
    work->local = 0;
    lh_bool_t ok =
        cnor_scheduler_init(&scheduler, &slot, 1) &&
        cnor_stack_task_init(&task, context->backend, context->task, context->host, &stack[1],
                             sizeof(stack) - sizeof(stack[0]), work->entry, work) &&
        cnor_module_task_add(&binding, runtime, CNOR_QEMU_MODULE_DYNAMIC_ID, &scheduler,
                             cnor_stack_task_resume, &task) == CNOR_OK &&
        pinned(runtime, native, work, unload) &&
        cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS && work->intervals == 1u &&
        work->local >= (lh_uaddr_t)&stack[1] &&
        work->local <= (lh_uaddr_t)stack + sizeof(stack) - sizeof(lh_u32_t) &&
        task.result == CNOR_TASK_YIELDED && !task.active && pinned(runtime, native, work, unload) &&
        cnor_module_task_detach(&binding) == CNOR_BUSY &&
        cnor_module_task_release(&binding) == CNOR_BUSY;
    if (ok)
    {
        ok = cancel_pending ? cnor_module_task_cancel(&binding) == CNOR_OK
                            : cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  task.result == CNOR_TASK_FINISHED && work->intervals == 2u &&
                                  cnor_module_task_detach(&binding) == CNOR_OK;
    }
    /* On failure, cancel the exact registration before invalidating any continuation. */
    if (cnor_module_task_cancel(&binding) != CNOR_OK || task.active)
    {
        return lh_bool_false;
    }
    ok = ok && cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE &&
         work->intervals == (cancel_pending ? 1u : 2u) && stack[0] == CNOR_QEMU_TASK_GUARD &&
         pinned(runtime, native, work, unload);
    /* The detached task cannot resume. Destroy the saved SP, entry and stack before release. */
    lh_memory_set(context->task, context->size, 0);
    lh_memory_set(context->host, context->size, 0);
    lh_memory_set(&task, sizeof(task), 0);
    task.result = CNOR_TASK_ERROR;
    lh_memory_set(stack, sizeof(stack), 0);
    ok = ok && cnor_stack_task_resume(&task) == CNOR_TASK_ERROR;
    ok = ok && cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE &&
         work->intervals == (cancel_pending ? 1u : 2u) && pinned(runtime, native, work, unload);
    lh_bool_t released = cnor_module_task_release(&binding) == CNOR_OK;
    return ok && released &&
           !cnor_service_ref_count(&runtime->registry, CNOR_QEMU_MODULE_DYNAMIC_ID);
}
