/**
 * @file
 * @brief Command shell on the multiboot target.
 */
#ifndef CNOR_X86_TARGET_SHELL_H
#define CNOR_X86_TARGET_SHELL_H

#include "targets/qemu/console/serial.h"
#include "targets/qemu/runtime.h"
#include "cnor/console/writer.h"
#include "cnor/memory/physical.h"
#include "lh/core/bool.h"

/**
 * @brief Run the common shell over the two multiboot page-table roots.
 * @param[in,out] physical Initialized physical allocator.
 * @param[in] runtime Borrowed native runtime binding with IRQs masked.
 * @param[in] serial Serial receiver, stopped on entry and return.
 * @param[in] writer Console output.
 * @return true if the shell ended by its exit command.
 */
lh_bool_t
cnor_qemu_x86_shell(cnor_physical_t *physical, const cnor_qemu_runtime_t *runtime,
                    const cnor_qemu_serial_t *serial, const cnor_console_writer_t *writer);

#endif /* CNOR_X86_TARGET_SHELL_H */
