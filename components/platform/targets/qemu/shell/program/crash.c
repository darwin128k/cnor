/**
 * @file
 * @brief Show that a memory fault ends this program and nothing else.
 */
#include "targets/qemu/shell/program/print.h"
#include "targets/qemu/shell/program/exit.h"
#include "targets/qemu/shell/layout.h"
#include "targets/qemu/program/call.h"
#include "targets/qemu/program/layout.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/addr.h"

/**
 * @brief Word that gives the program a writable page of its own.
 */
static volatile lh_u32_t allowed;

void
cnor_qemu_program_main(void)
{
    allowed = 1u;
    cnor_qemu_shell_print("writing to read-only code\n");
    *(volatile lh_u32_t *)(lh_uaddr_t)CNOR_QEMU_PROGRAM_CODE = allowed;
    cnor_qemu_shell_print("the write was not stopped\n");
    cnor_qemu_shell_exit(CNOR_QEMU_SHELL_FAILURE);
}
