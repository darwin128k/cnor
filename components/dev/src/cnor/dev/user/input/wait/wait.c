/**
 * @file
 * @brief Translate input scheduler readiness into the existing syscall disposition.
 */
#include "cnor/dev/user/input/wait.h"
#include "cnor/dev/input/wait.h"

cnor_syscall_result_t
cnor_dev_user_input_wait(void *context, const void *provider)
{
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    cnor_scheduler_wait_result_t wait = cnor_dev_input_wait_for(context, provider);
    if (wait != CNOR_WAIT_ERROR)
    {
        result.status = CNOR_SYSCALL_OK;
        result.action = wait == CNOR_WAIT_BLOCKED ? CNOR_SYSCALL_BLOCK : CNOR_SYSCALL_RETURN;
    }
    return result;
}
