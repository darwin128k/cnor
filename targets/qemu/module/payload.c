/**
 * @file
 * @brief Independent position-independent native C99 module, not linked to the kernel.
 */
#include "targets/qemu/module/fixture.h"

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
    ++fixture->stops;
}
