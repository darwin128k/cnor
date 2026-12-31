/**
 * @file
 * @brief Command shell on the Versatile/PB.
 */
#ifndef CNOR_VERSATILE_SHELL_H
#define CNOR_VERSATILE_SHELL_H

#include "targets/qemu/arm/memory/layout.h"
#include "targets/qemu/console/serial.h"
#include "targets/qemu/runtime.h"
#include "cnor/console/writer.h"
#include "cnor/memory/physical.h"
#include "lh/core/bool.h"

/**
 * @brief Run the common shell over the two board-owned page-table roots.
 * @param[in,out] physical Initialized physical allocator.
 * @param[in] layout Board memory binding and native root storage.
 * @param[in] runtime Borrowed native runtime binding with IRQs masked.
 * @param[in] serial Serial receiver, stopped on entry and return.
 * @param[in] writer Console output.
 * @return true if the shell ended by its exit command.
 */
lh_bool_t
cnor_versatile_shell(cnor_physical_t *physical, const cnor_qemu_arm_memory_t *layout,
                     const cnor_qemu_runtime_t *runtime, const cnor_qemu_serial_t *serial,
                     const cnor_console_writer_t *writer);

#endif /* CNOR_VERSATILE_SHELL_H */
