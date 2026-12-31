/**
 * @file
 * @brief Native user application with no board address or driver knowledge.
 */
#include "targets/qemu/program/services/app.h"
#include "targets/qemu/program/services/layout.h"
#include "targets/qemu/program/layout.h"
#include "targets/qemu/program/call.h"
#include "cnor/user/service/abi.h"
#include "cnor/dev/user/abi.h"
#include "cnor/dev/input/event.h"
#include "cnor/syscall/result.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief Wait for a normalized event through the granted input descriptor.
 * @param[in] handle Live process-local input token.
 * @param[in] action Expected normalized action on the up key.
 * @return true for the expected event.
 */
static lh_bool_t
wait_event(lh_u32_t handle, cnor_dev_input_action_t action)
{
    lh_u32_t value;
    lh_u32_t status;
    do
    {
        if (cnor_qemu_program_call(CNOR_USER_SERVICE_WAIT, handle, 0, &value) != CNOR_SYSCALL_OK)
        {
            return lh_bool_false;
        }
        status = cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, handle, 0, &value);
    } while (status == CNOR_SYSCALL_UNAVAILABLE);
    return status == CNOR_SYSCALL_OK &&
           value ==
               (((lh_u32_t)action << CNOR_DEV_USER_INPUT_ACTION_SHIFT) | CNOR_DEV_INPUT_KEY_UP);
}

lh_bool_t
cnor_qemu_program_services(void)
{
    lh_u32_t input, display, stale, ignored;
    if (cnor_qemu_program_call(CNOR_USER_SERVICE_OPEN, CNOR_QEMU_SERVICE_DENIED, 0, &ignored) !=
            CNOR_SYSCALL_DENIED ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_OPEN, CNOR_QEMU_SERVICE_INPUT, 0, &stale) !=
            CNOR_SYSCALL_OK ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_CLOSE, stale, 0, &ignored) != CNOR_SYSCALL_OK ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_OPEN, CNOR_QEMU_SERVICE_INPUT, 0, &input) !=
            CNOR_SYSCALL_OK ||
        input == stale ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, stale, 0, &ignored) !=
            CNOR_SYSCALL_DENIED ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_WAIT, stale, 0, &ignored) != CNOR_SYSCALL_DENIED ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_OPEN, CNOR_QEMU_SERVICE_DISPLAY, 0, &display) !=
            CNOR_SYSCALL_OK ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_WAIT, display, 0, &ignored) !=
            CNOR_SYSCALL_DENIED ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_WAIT, input, 1, &ignored) != CNOR_SYSCALL_DENIED ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, input, 1, &ignored) !=
            CNOR_SYSCALL_DENIED ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, display, LH_U32_T_MAX, &ignored) !=
            CNOR_SYSCALL_DENIED ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, display, 0, &ignored) !=
            CNOR_SYSCALL_DENIED)
    {
        return lh_bool_false;
    }
    if (!wait_event(input, CNOR_DEV_INPUT_ACTION_PRESS) ||
        !wait_event(input, CNOR_DEV_INPUT_ACTION_RELEASE))
    {
        return lh_bool_false;
    }
    lh_u32_t request[CNOR_DEV_USER_FILL_WORDS] = {CNOR_QEMU_SERVICE_X, CNOR_QEMU_SERVICE_Y,
                                                  CNOR_QEMU_SERVICE_WIDTH, CNOR_QEMU_SERVICE_HEIGHT,
                                                  CNOR_QEMU_SERVICE_COLOR};
    request[2] = LH_U32_T_MAX;
    if (cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, display, (lh_u32_t)(lh_uaddr_t)request,
                               &ignored) != CNOR_SYSCALL_DENIED)
    {
        return lh_bool_false;
    }
    request[2] = CNOR_QEMU_SERVICE_WIDTH;
    if (cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, display, (lh_u32_t)(lh_uaddr_t)request,
                               &ignored) != CNOR_SYSCALL_OK)
    {
        return lh_bool_false;
    }
    /* Leave the display token live deliberately: terminal detach must release it. */
    return cnor_qemu_program_call(CNOR_USER_SERVICE_CLOSE, input, 0, &ignored) == CNOR_SYSCALL_OK;
}
