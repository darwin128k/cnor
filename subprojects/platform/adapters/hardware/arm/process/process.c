/**
 * @file
 * @brief Forward native arm user traps through the portable process contract.
 */
#include "adapters/hardware/arm/process/process.h"
#include "adapters/hardware/arm/process/layout.h"
#include "adapters/hardware/arm/exception/layout.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Borrowed running user session on the single CPU.
 */
static cnor_process_session_t *current;

cnor_bool_t
cnor_arm_process_enter(cnor_process_session_t *session, cnor_uintptr_t entry, cnor_uintptr_t stack,
                       cnor_bool_t resume)
{
    if (!session || session->outcome != CNOR_PROCESS_RUNNING || current)
    {
        return CNOR_FALSE;
    }
    cnor_arm_process_context_t *context = session->image->continuation;
    if (!context)
    {
        return CNOR_FALSE;
    }
    if (!resume)
    {
        for (cnor_size_t i = 0; i < CNOR_ARM_PROCESS_WORDS; ++i)
        {
            context->words[i] = 0;
        }
        context->words[CNOR_ARM_PROCESS_PC] = (cnor_uint32_t)entry;
        context->words[CNOR_ARM_PROCESS_SP] = (cnor_uint32_t)stack;
        context->words[CNOR_ARM_PROCESS_FLAGS] =
            session->image->interrupt ? CNOR_ARM_PROCESS_IRQ_FLAGS : CNOR_ARM_PROCESS_USER_FLAGS;
    }
    current = session;
    cnor_arm_process_enter_native(context->words);
    current = CNOR_NULL;
    return session->outcome != CNOR_PROCESS_RUNNING;
}

/**
 * @brief Retain the native register image before freeing the trusted trap stack.
 * @param[in] frame Current native saved register frame.
 */
static void
save_frame(const cnor_uint32_t *frame)
{
    cnor_arm_process_context_t *context = current->image->continuation;
    for (cnor_size_t i = 0; i < CNOR_ARM_PROCESS_WORDS; ++i)
    {
        context->words[i] = frame[i];
    }
}

cnor_bool_t
cnor_arm_process_interrupt(cnor_uint32_t *frame)
{
    if (!frame || !cnor_process_interrupt(current))
    {
        return CNOR_FALSE;
    }
    save_frame(frame);
    return CNOR_TRUE;
}

cnor_bool_t
cnor_arm_process_dispatch(cnor_uint32_t *frame)
{
    if (!current || !frame)
    {
        return CNOR_FALSE;
    }
    cnor_syscall_request_t request = {frame[CNOR_ARM_CALL_NUMBER], frame[CNOR_ARM_CALL_FIRST],
                                      frame[CNOR_ARM_CALL_SECOND]};
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    cnor_bool_t resume = cnor_process_trap(current, &request, &result);
    frame[CNOR_ARM_CALL_NUMBER] = result.status;
    frame[CNOR_ARM_CALL_FIRST] = result.value;
    if (current->outcome == CNOR_PROCESS_SUSPENDED || current->outcome == CNOR_PROCESS_BLOCKED)
    {
        save_frame(frame);
    }
    return resume;
}

cnor_bool_t
cnor_arm_process_fault(cnor_uint32_t address, cnor_uint32_t status)
{
    cnor_exception_reason_t reason;
    switch (status & CNOR_ARM_FAULT_STATUS_MASK)
    {
    case CNOR_ARM_FAULT_SECTION_TRANSLATION:
    case CNOR_ARM_FAULT_PAGE_TRANSLATION:
        reason = CNOR_EXCEPTION_NOT_PRESENT;
        break;
    case CNOR_ARM_FAULT_SECTION_PERMISSION:
    case CNOR_ARM_FAULT_PAGE_PERMISSION:
        reason = CNOR_EXCEPTION_PROTECTION;
        break;
    default:
        return CNOR_FALSE;
    }
    return cnor_process_fault(current, address, reason);
}
