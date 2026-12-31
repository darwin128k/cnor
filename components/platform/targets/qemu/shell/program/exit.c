/**
 * @file
 * @brief Leave the calling program for good.
 */
#include "targets/qemu/shell/program/exit.h"
#include "targets/qemu/program/call.h"
#include "targets/qemu/program/layout.h"

void
cnor_qemu_shell_exit(lh_u32_t code)
{
    for (;;)
    {
        lh_u32_t ignored;
        (void)cnor_qemu_program_call(CNOR_QEMU_PROGRAM_EXIT, code, 0, &ignored);
    }
}
