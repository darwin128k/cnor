/**
 * @file
 * @brief Greet whoever is named in the argument.
 */
#include "targets/qemu/shell/program/print.h"
#include "targets/qemu/shell/program/exit.h"
#include "targets/qemu/shell/layout.h"
#include "targets/qemu/program/call.h"
#include "cnor/sys/user/process/abi.h"
#include "cnor/syscall/result.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/addr.h"

/**
 * @brief Argument of this program.
 */
static char argument[CNOR_SYS_USER_PROCESS_ARGUMENT_BYTES];

void
cnor_qemu_program_main(void)
{
    lh_u32_t length;
    if (cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_ARGUMENT, (lh_u32_t)(lh_uaddr_t)argument,
                               sizeof(argument), &length) != CNOR_SYSCALL_OK)
    {
        cnor_qemu_shell_exit(CNOR_QEMU_SHELL_FAILURE);
    }
    cnor_qemu_shell_print("Hello, ");
    cnor_qemu_shell_print(length ? argument : "world");
    cnor_qemu_shell_print("!\n");
    cnor_qemu_shell_exit(CNOR_QEMU_SHELL_SUCCESS);
}
