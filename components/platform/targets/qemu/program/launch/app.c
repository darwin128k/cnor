/**
 * @file
 * @brief User side of the launch fixture, with no knowledge of the kernel.
 */
#include "targets/qemu/program/launch/app.h"
#include "targets/qemu/program/launch/layout.h"
#include "targets/qemu/program/call.h"
#include "targets/qemu/program/layout.h"
#include "cnor/sys/user/process/abi.h"
#include "cnor/syscall/result.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief Request one program.
 * @param[in] path Terminated user pathname.
 * @param[out] token Output token.
 * @return Common syscall status.
 */
static lh_u32_t
run(const char *path, lh_u32_t *token)
{
    return cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_RUN, (lh_u32_t)(lh_uaddr_t)path, 0, token);
}

/**
 * @brief Sleep until a program has ended, then collect its result.
 * @param[in] token Live token.
 * @param[in] state Expected final state.
 * @param[in] code Expected exit code.
 * @return true if both match and the token is gone afterwards.
 */
static lh_bool_t
ends(lh_u32_t token, lh_u32_t state, lh_u32_t code)
{
    lh_u32_t value;
    return cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_COLLECT, token, 0, &value) ==
               CNOR_SYSCALL_UNAVAILABLE &&
           cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_WAIT, token, 0, &value) ==
               CNOR_SYSCALL_OK &&
           cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_STATUS, token, 0, &value) ==
               CNOR_SYSCALL_OK &&
           value == state &&
           cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_COLLECT, token, 0, &value) ==
               CNOR_SYSCALL_OK &&
           value == code &&
           cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_STATUS, token, 0, &value) ==
               CNOR_SYSCALL_DENIED;
}

lh_bool_t
cnor_qemu_program_launch_app(void)
{
    lh_u32_t token, ignored;
    if (run(CNOR_QEMU_LAUNCH_PARENT, &ignored) != CNOR_SYSCALL_DENIED ||
        cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_RUN, 0, 0, &ignored) != CNOR_SYSCALL_DENIED ||
        run(CNOR_QEMU_LAUNCH_CHILD, &token) != CNOR_SYSCALL_OK ||
        run(CNOR_QEMU_LAUNCH_CHILD, &ignored) != CNOR_SYSCALL_UNAVAILABLE ||
        !ends(token, CNOR_SYS_USER_PROCESS_EXITED, CNOR_QEMU_PROGRAM_SUCCESS) ||
        run(CNOR_QEMU_LAUNCH_BROKEN, &token) != CNOR_SYSCALL_OK ||
        !ends(token, CNOR_SYS_USER_PROCESS_FAILED, 0) ||
        run(CNOR_QEMU_LAUNCH_FAULT, &token) != CNOR_SYSCALL_OK ||
        !ends(token, CNOR_SYS_USER_PROCESS_FAULTED, 0) ||
        run(CNOR_QEMU_LAUNCH_SLEEP, &token) != CNOR_SYSCALL_OK)
    {
        return lh_bool_false;
    }
    /* Let the last child start, then leave without waiting: the kernel has to clean up. */
    return cnor_qemu_program_call(CNOR_QEMU_PROGRAM_YIELD, 0, 0, &ignored) == CNOR_SYSCALL_OK &&
           cnor_qemu_program_call(CNOR_SYS_USER_PROCESS_STATUS, token, 0, &ignored) ==
               CNOR_SYSCALL_OK &&
           ignored == CNOR_SYS_USER_PROCESS_LIVE;
}
