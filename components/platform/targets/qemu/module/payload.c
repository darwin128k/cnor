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
    ++fixture->stops;
}
