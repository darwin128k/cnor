/**
 * @file
 * @brief Give the common shell its page-table roots.
 */
#include "targets/x86/multiboot/shell.h"
#include "targets/x86/multiboot/roots.h"
#include "targets/qemu/shell/host.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_qemu_x86_shell(cnor_physical_t *physical, const cnor_qemu_runtime_t *runtime,
                    const cnor_qemu_serial_t *serial, const cnor_console_writer_t *writer)
{
    /* The devices need no mapping: this board reaches them through ports. */
    cnor_qemu_x86_roots_t roots;
    return cnor_qemu_x86_roots_init(&roots) &&
           cnor_qemu_shell(physical, &roots.native, runtime, serial, writer);
}
