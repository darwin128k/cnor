/**
 * @file
 * @brief Give the common shell its page-table roots and the devices it runs with.
 */
#include "targets/arm/versatile/shell.h"
#include "targets/arm/versatile/layout.h"
#include "targets/qemu/arm/memory/roots.h"
#include "targets/qemu/shell/host.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_versatile_shell(cnor_physical_t *physical, const cnor_qemu_arm_memory_t *layout,
                     const cnor_qemu_runtime_t *runtime, const cnor_qemu_serial_t *serial,
                     const cnor_console_writer_t *writer)
{
    cnor_qemu_arm_roots_t roots;
    return cnor_qemu_arm_roots_init(&roots, layout) &&
           cnor_qemu_arm_roots_map_device(&roots, layout->irq) &&
           cnor_qemu_arm_roots_map_device(&roots, layout->timer) &&
           cnor_qemu_arm_roots_map_device(&roots, CNOR_VERSATILE_UART_BASE) &&
           cnor_qemu_shell(physical, &roots.native, runtime, serial, writer);
}
