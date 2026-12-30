/**
 * @file
 * @brief Native user application with no board address or driver knowledge.
 */
#include "targets/qemu/program/services/app.h"
#include "targets/qemu/program/services/layout.h"
#include "targets/qemu/program/layout.h"
#include "targets/qemu/program/call.h"
#include "cnor/user/service/abi.h"
#include "cnor/user/device/abi.h"
#include "cnor/input/event.h"
#include "cnor/syscall/result.h"
#include "cnor/types/numeric.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Wait for a normalized event through the granted input descriptor.
 * @param[in] handle Live process-local input token.
 * @param[in] action Expected normalized action on the up key.
 * @return true for the expected event.
 */
static cnor_bool_t
wait_event(cnor_uint32_t handle, cnor_input_action_t action)
{
    cnor_uint32_t value;
    cnor_uint32_t status;
    do
    {
        if (cnor_qemu_program_call(CNOR_USER_SERVICE_WAIT, handle, 0, &value) != CNOR_SYSCALL_OK)
        {
            return CNOR_FALSE;
        }
        status = cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, handle, 0, &value);
    } while (status == CNOR_SYSCALL_UNAVAILABLE);
    return status == CNOR_SYSCALL_OK &&
           value == (((cnor_uint32_t)action << CNOR_USER_INPUT_ACTION_SHIFT) | CNOR_KEY_UP);
}

cnor_bool_t
cnor_qemu_program_services(void)
{
    cnor_uint32_t input, display, stale, ignored;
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
        cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, display, CNOR_UINT32_MAX, &ignored) !=
            CNOR_SYSCALL_DENIED ||
        cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, display, 0, &ignored) !=
            CNOR_SYSCALL_DENIED)
    {
        return CNOR_FALSE;
    }
    if (!wait_event(input, CNOR_KEY_PRESS) || !wait_event(input, CNOR_KEY_RELEASE))
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t request[CNOR_USER_FILL_WORDS] = {
        CNOR_QEMU_SERVICE_X, CNOR_QEMU_SERVICE_Y, CNOR_QEMU_SERVICE_WIDTH, CNOR_QEMU_SERVICE_HEIGHT,
        CNOR_QEMU_SERVICE_COLOR};
    request[2] = CNOR_UINT32_MAX;
    if (cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, display,
                               (cnor_uint32_t)(cnor_uintptr_t)request,
                               &ignored) != CNOR_SYSCALL_DENIED)
    {
        return CNOR_FALSE;
    }
    request[2] = CNOR_QEMU_SERVICE_WIDTH;
    if (cnor_qemu_program_call(CNOR_USER_SERVICE_INVOKE, display,
                               (cnor_uint32_t)(cnor_uintptr_t)request, &ignored) != CNOR_SYSCALL_OK)
    {
        return CNOR_FALSE;
    }
    /* Leave the display token live deliberately: terminal detach must release it. */
    return cnor_qemu_program_call(CNOR_USER_SERVICE_CLOSE, input, 0, &ignored) == CNOR_SYSCALL_OK;
}
