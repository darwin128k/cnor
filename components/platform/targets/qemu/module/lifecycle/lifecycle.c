/**
 * @file lifecycle.c
 * @brief Exercise all managed resources together against a real staged image.
 */
#include "targets/qemu/module/lifecycle.h"
#include "targets/qemu/module/contracts.h"
#include "cnor/module/irq.h"
#include "cnor/module/timer.h"
#include "cnor/module/deadline.h"
#include "cnor/module/task.h"
#include "cnor/service.h"
#include "cnor/irq.h"
#include "cnor/timer.h"
#include "cnor/time/deadline.h"
#include "cnor/scheduler.h"
#include "lh/core/null.h"

/**
 * @brief Record controller acknowledgment, independent of the loaded handler.
 * @param[in,out] context Resident counter.
 * @param[in] source Controller-local line.
 */
static void
complete(void *context, lh_u32_t source)
{
    (void)source;
    ++*(unsigned *)context;
}

/**
 * @brief Accept programming of the logical fixture timer.
 * @param[in,out] context Borrowed resident stop counter, unused here.
 * @param[in] frequency_hz Requested frequency.
 * @return true for nonzero frequency.
 */
static lh_bool_t
program(void *context, lh_u32_t frequency_hz)
{
    (void)context;
    return frequency_hz != 0;
}

/**
 * @brief Record fixture timer stop.
 * @param[in,out] context Resident counter.
 */
static void
stop_timer(void *context)
{
    ++*(unsigned *)context;
}

/**
 * @brief Check actual executable mapping and ordinary busy unload under a lease.
 * @param[in] runtime Borrowed module namespace.
 * @param[in] native Borrowed executable backend.
 * @param[in] work Borrowed native callback state.
 * @param[in] unload Ordinary busy unload probe.
 * @param[in] count Expected nonzero live root references.
 * @return true when the exact reference count and protected mapping survive unload.
 */
static lh_bool_t
pinned(const cnor_module_runtime_t *runtime, const cnor_qemu_module_native_t *native,
       const cnor_qemu_module_work_t *work, cnor_qemu_module_lifecycle_unload_fn_t unload,
       lh_usize_t count)
{
    return cnor_service_ref_count(&runtime->registry, CNOR_QEMU_MODULE_DYNAMIC_ID) == count &&
           unload() && cnor_qemu_module_contains(native, (lh_uaddr_t)work->irq) &&
           cnor_qemu_module_contains(native, (lh_uaddr_t)work->timer) &&
           cnor_qemu_module_contains(native, (lh_uaddr_t)work->deadline) &&
           cnor_qemu_module_contains(native, (lh_uaddr_t)work->task);
}

lh_bool_t
cnor_qemu_module_lifecycle_probe(cnor_module_runtime_t *runtime,
                                 const cnor_qemu_module_native_t *native,
                                 cnor_qemu_module_work_t *work,
                                 cnor_qemu_module_lifecycle_unload_fn_t unload,
                                 lh_bool_t cancel_pending)
{
    /* Stable even if a failed cleanup leaves a reference held until smoke failure. */
    static cnor_module_irq_t irq;
    static cnor_module_timer_t timer_binding;
    static cnor_module_deadline_t deadline;
    static cnor_module_task_t task;
    static cnor_irq_dispatcher_t dispatcher;
    static cnor_irq_slot_t irq_slot;
    static cnor_timer_t timer;
    static cnor_timer_backend_t backend;
    static cnor_deadline_queue_t queue;
    static cnor_deadline_slot_t alarm;
    static cnor_scheduler_t scheduler;
    static cnor_task_slot_t task_slot;
    static unsigned completed;
    static unsigned stops;
    if (!runtime || !native || !work || !unload ||
        cnor_service_ref_count(&runtime->registry, CNOR_QEMU_MODULE_DYNAMIC_ID) || irq.self ||
        timer_binding.self || deadline.self || task.self ||
        !cnor_qemu_module_contains(native, (lh_uaddr_t)work->irq) ||
        !cnor_qemu_module_contains(native, (lh_uaddr_t)work->timer) ||
        !cnor_qemu_module_contains(native, (lh_uaddr_t)work->deadline) ||
        !cnor_qemu_module_contains(native, (lh_uaddr_t)work->task))
    {
        return lh_bool_false;
    }
    completed = 0;
    stops = 0;
    backend = (cnor_timer_backend_t){program, stop_timer, &stops};
    lh_bool_t ok = cnor_irq_init(&dispatcher, &irq_slot, 1, complete, &completed) &&
                   cnor_timer_init(&timer, &backend) && cnor_deadline_init(&queue, &alarm, 1, 0) &&
                   cnor_scheduler_init(&scheduler, &task_slot, 1) &&
                   cnor_module_irq_bind(&irq, runtime, CNOR_QEMU_MODULE_DYNAMIC_ID, &dispatcher, 0,
                                        work->irq, work) == CNOR_OK &&
                   cnor_module_timer_start(&timer_binding, runtime, CNOR_QEMU_MODULE_DYNAMIC_ID,
                                           &timer, 100, work->timer, work) == CNOR_OK &&
                   cnor_module_deadline_schedule(&deadline, runtime, CNOR_QEMU_MODULE_DYNAMIC_ID,
                                                 &queue, 2, work->deadline, work) == CNOR_OK &&
                   cnor_module_task_add(&task, runtime, CNOR_QEMU_MODULE_DYNAMIC_ID, &scheduler,
                                        work->task, work) == CNOR_OK &&
                   pinned(runtime, native, work, unload, 4) && cnor_irq_dispatch(&dispatcher, 0) &&
                   work->irqs == 1u && work->source == 0u && completed == 1u &&
                   cnor_timer_notify(&timer) && work->ticks == 1u &&
                   cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                   work->steps == 1u && pinned(runtime, native, work, unload, 4);
    if (ok)
    {
        ok = cancel_pending
                 ? cnor_module_deadline_cancel(&deadline) == CNOR_OK
                 : cnor_deadline_advance(&queue, 2) && work->deadlines == 1u && work->now == 2u;
        ok = ok && !deadline.self && pinned(runtime, native, work, unload, 3) &&
             cnor_module_irq_unbind(&irq) == CNOR_OK && !cnor_irq_dispatch(&dispatcher, 0) &&
             work->irqs == 1u && completed == 2u && pinned(runtime, native, work, unload, 2) &&
             cnor_module_timer_stop(&timer_binding) == CNOR_OK && !cnor_timer_notify(&timer) &&
             work->ticks == 1u && stops == 1u && pinned(runtime, native, work, unload, 1);
    }
    if (ok)
    {
        ok = cancel_pending ? cnor_module_task_cancel(&task) == CNOR_OK && work->steps == 1u
                            : cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
                                  work->steps == 2u && cnor_module_task_detach(&task) == CNOR_OK;
        ok = ok && cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_IDLE &&
             pinned(runtime, native, work, unload, 1) &&
             cnor_module_task_release(&task) == CNOR_OK && cnor_deadline_advance(&queue, 2) &&
             work->deadlines == (cancel_pending ? 0u : 1u) &&
             !cnor_service_ref_count(&runtime->registry, CNOR_QEMU_MODULE_DYNAMIC_ID);
    }
    /* Always detach exact synthetic registrations before allowing image teardown. */
    lh_bool_t task_detached = cnor_module_task_cancel(&task) == CNOR_OK;
    lh_bool_t task_released = task_detached && cnor_module_task_release(&task) == CNOR_OK;
    lh_bool_t deadline_detached = cnor_module_deadline_cancel(&deadline) == CNOR_OK;
    lh_bool_t timer_stopped = cnor_module_timer_stop(&timer_binding) == CNOR_OK;
    lh_bool_t irq_detached = cnor_module_irq_unbind(&irq) == CNOR_OK;
    return ok && task_released && deadline_detached && timer_stopped && irq_detached;
}
