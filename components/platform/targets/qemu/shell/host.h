/**
 * @file
 * @brief Kernel side of the command shell, common to all boards.
 */
#ifndef CNOR_QEMU_SHELL_HOST_H
#define CNOR_QEMU_SHELL_HOST_H

#include "targets/qemu/console/serial.h"
#include "targets/qemu/program/native.h"
#include "targets/qemu/runtime.h"
#include "cnor/console/writer.h"
#include "cnor/fs.h"
#include "cnor/memory/physical.h"
#include "lh/core/bool.h"

/**
 * @brief Received bytes that can wait for the shell, enough for a pasted script.
 */
#ifndef CNOR_QEMU_SHELL_QUEUE_BYTES
#    define CNOR_QEMU_SHELL_QUEUE_BYTES 1024u
#endif /* CNOR_QEMU_SHELL_QUEUE_BYTES */

/**
 * @brief Run the shell program until it exits.
 * @param[in,out] physical Initialized allocator of identity-accessible frames.
 * @param[in] native Board operations and two inactive roots: one for the shell and
 * one for the program that it runs.
 * @param[in] runtime Borrowed common runtime binding with IRQs masked.
 * @param[in] serial Board serial receiver, stopped on entry and return.
 * @param[in] writer Console output, usable while either root is active.
 * @param[in] disk Writable volume to mount at /disk, or NULL if there is none. Its
 * device must be usable while either root is active.
 * @return true if the shell ended by its exit command and nothing was left behind.
 */
lh_bool_t
cnor_qemu_shell(cnor_physical_t *physical, const cnor_qemu_program_native_t *native,
                const cnor_qemu_runtime_t *runtime, const cnor_qemu_serial_t *serial,
                const cnor_console_writer_t *writer, const cnor_fs_t *disk);

#endif /* CNOR_QEMU_SHELL_HOST_H */
