/**
 * @file
 * @brief Independent position-independent native C11 module, not linked to the kernel.
 */
#include "targets/qemu/module/fixture.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Bind the synthetic device using code in the separately loaded image.
 * @param[in,out] context Trusted fixture state.
 * @param[in] device Validated device description.
 * @return true on successful activation.
 */
lh_bool_t
cnor_qemu_native_driver_probe(void *context, const cnor_dev_t *device)
{
    cnor_qemu_module_fixture_t *fixture = context;
    if (!fixture || !device || !device->id || fixture->cookie != CNOR_QEMU_MODULE_STARTED ||
        fixture->probes != fixture->removes)
    {
        return lh_bool_false;
    }
    ++fixture->probes;
    return lh_bool_true;
}

/**
 * @brief Quiesce the synthetic device before native module stop.
 * @param[in,out] context Trusted fixture state.
 * @return true after successful removal.
 */
lh_bool_t
cnor_qemu_native_driver_remove(void *context)
{
    cnor_qemu_module_fixture_t *fixture = context;
    if (!fixture || fixture->cookie != CNOR_QEMU_MODULE_STARTED ||
        fixture->probes != fixture->removes + 1u)
    {
        return lh_bool_false;
    }
    ++fixture->removes;
    return lh_bool_true;
}

/**
 * @brief Resolve local code pointers relative to the copied payload.
 * @param[out] probe Driver probe callback.
 * @param[out] remove Driver remove callback.
 */
void
cnor_qemu_native_driver_callbacks(cnor_dev_driver_probe_fn_t *probe,
                                  cnor_dev_driver_remove_fn_t *remove)
    __attribute__((visibility("hidden")));

/**
 * @brief Record one IRQ delivery from the loaded image.
 * @param[in,out] context Trusted callback state.
 * @param[in] source Controller-local source.
 */
void
cnor_qemu_native_work_irq(void *context, lh_u32_t source)
{
    cnor_qemu_module_work_t *work = context;
    ++work->irqs;
    work->source = source;
}

/**
 * @brief Record a timer notification from the loaded image.
 * @param[in,out] context Trusted callback state.
 */
void
cnor_qemu_native_work_timer(void *context)
{
    ++((cnor_qemu_module_work_t *)context)->ticks;
}

/**
 * @brief Record one logical deadline from the loaded image.
 * @param[in,out] context Trusted callback state.
 * @param[in] now Delivered logical tick.
 */
void
cnor_qemu_native_work_deadline(void *context, lh_u64_t now)
{
    cnor_qemu_module_work_t *work = context;
    ++work->deadlines;
    work->now = now;
}

/**
 * @brief Yield once and then finish from the loaded image.
 * @param[in,out] context Trusted task state.
 * @return Yielded on the first interval, finished thereafter.
 */
cnor_task_result_t
cnor_qemu_native_work_task(void *context)
{
    return ++((cnor_qemu_module_work_t *)context)->steps == 1u ? CNOR_TASK_YIELDED
                                                               : CNOR_TASK_FINISHED;
}

/**
 * @brief Resolve local callback addresses relative to the copied payload.
 * @param[out] irq Interrupt callback.
 * @param[out] timer Timer listener.
 * @param[out] deadline Deadline handler.
 * @param[out] task Task resume callback.
 */
void
cnor_qemu_native_work_callbacks(cnor_irq_handler_fn_t *irq, cnor_timer_listener_fn_t *timer,
                                cnor_deadline_handler_fn_t *deadline, cnor_task_resume_fn_t *task)
    __attribute__((visibility("hidden")));

/**
 * @brief Preserve a real local variable across a resident scheduler suspension.
 * @param[in,out] context Trusted stack probe observations.
 * @param[in] control Borrowed yield operation.
 * @return true only after successful native resumption with intact local state.
 */
lh_bool_t
cnor_qemu_native_stack_entry(void *context, const cnor_task_control_t *control)
{
    cnor_qemu_module_task_work_t *work = context;
    volatile lh_u32_t local = CNOR_QEMU_MODULE_COOKIE;
    work->local = (lh_uaddr_t)&local;
    ++work->intervals;
    if (!control->yield(control->context) || local != CNOR_QEMU_MODULE_COOKIE ||
        work->local != (lh_uaddr_t)&local)
    {
        return lh_bool_false;
    }
    ++work->intervals;
    return lh_bool_true;
}

/**
 * @brief Resolve the relocated stackful entry relative to the copied payload.
 * @param[out] entry Native stackful task entry.
 */
void
cnor_qemu_native_stack_callback(cnor_task_entry_fn_t *entry) __attribute__((visibility("hidden")));

cnor_status_t
cnor_native_module_start(void *context, const cnor_boot_info_t *boot)
{
    cnor_qemu_module_fixture_t *fixture = context;
    if (!fixture || !boot || boot->version != CNOR_BOOT_VERSION || !boot->memory_count ||
        fixture->cookie != CNOR_QEMU_MODULE_COOKIE || !fixture->input)
    {
        return CNOR_START_FAILED;
    }
    const cnor_qemu_module_input_t *input = fixture->input;
    if (!input->read)
    {
        return CNOR_START_FAILED;
    }
    fixture->result.value = input->read(input->context);
    fixture->cookie = CNOR_QEMU_MODULE_STARTED;
    cnor_qemu_native_driver_callbacks(&fixture->driver.probe, &fixture->driver.remove);
    cnor_qemu_native_work_callbacks(&fixture->work.irq, &fixture->work.timer,
                                    &fixture->work.deadline, &fixture->work.task);
    cnor_qemu_native_stack_callback(&fixture->work.stack.entry);
    ++fixture->starts;
    return CNOR_OK;
}

void
cnor_native_module_stop(void *context)
{
    cnor_qemu_module_fixture_t *fixture = context;
    const cnor_qemu_module_input_t *input = fixture->input;
    fixture->result.value = input->read(input->context);
    fixture->cookie = CNOR_QEMU_MODULE_STOPPED;
    fixture->driver.probe = lh_null;
    fixture->driver.remove = lh_null;
    fixture->work.irq = lh_null;
    fixture->work.timer = lh_null;
    fixture->work.deadline = lh_null;
    fixture->work.task = lh_null;
    fixture->work.stack.entry = lh_null;
    ++fixture->stops;
}
