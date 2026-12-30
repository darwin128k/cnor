/**
 * @file
 * @brief Forward native x86 user traps through the portable process contract.
 */
#include "adapters/hardware/x86/process/process.h"
#include "adapters/hardware/x86/process/layout.h"
#include "adapters/hardware/x86/exception/layout.h"
#include "adapters/hardware/x86/interrupt/table.h"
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
cnor_x86_process_enter(cnor_process_session_t *session, cnor_uintptr_t entry, cnor_uintptr_t stack,
                       cnor_bool_t resume)
{
    if (!session || session->outcome != CNOR_PROCESS_RUNNING || current ||
        !cnor_x86_interrupt_user_gate(CNOR_X86_SYSCALL_VECTOR, cnor_x86_process_trap_entry))
    {
        return CNOR_FALSE;
    }
    cnor_x86_process_context_t *context = session->image->continuation;
    if (!context)
    {
        return CNOR_FALSE;
    }
    if (!resume)
    {
        for (cnor_size_t i = 0; i < CNOR_X86_PROCESS_WORDS; ++i)
        {
            context->words[i] = 0;
        }
        context->words[CNOR_X86_PROCESS_PC] = (cnor_uint32_t)entry;
        context->words[CNOR_X86_PROCESS_SP] = (cnor_uint32_t)stack;
        context->words[CNOR_X86_PROCESS_FLAGS] =
            session->image->interrupt ? CNOR_X86_PROCESS_IRQ_FLAGS : CNOR_X86_PROCESS_USER_FLAGS;
        context->words[CNOR_X86_PROCESS_CS] = CNOR_X86_PROCESS_USER_CS;
        context->words[CNOR_X86_PROCESS_SS] = CNOR_X86_PROCESS_USER_SS;
    }
    current = session;
    cnor_x86_process_enter_native(context->words);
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
    cnor_x86_process_context_t *context = current->image->continuation;
    for (cnor_size_t i = 0; i < CNOR_X86_PROCESS_WORDS; ++i)
    {
        context->words[i] = frame[i];
    }
}

cnor_bool_t
cnor_x86_process_interrupt(cnor_uint32_t *frame)
{
    if (!frame || !cnor_process_interrupt(current))
    {
        return CNOR_FALSE;
    }
    save_frame(frame);
    return CNOR_TRUE;
}

cnor_bool_t
cnor_x86_process_dispatch(cnor_uint32_t *frame)
{
    if (!current || !frame)
    {
        return CNOR_FALSE;
    }
    cnor_syscall_request_t request = {frame[CNOR_X86_CALL_NUMBER], frame[CNOR_X86_CALL_FIRST],
                                      frame[CNOR_X86_CALL_SECOND]};
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    cnor_bool_t resume = cnor_process_trap(current, &request, &result);
    frame[CNOR_X86_CALL_NUMBER] = result.status;
    frame[CNOR_X86_CALL_FIRST] = result.value;
    if (current->outcome == CNOR_PROCESS_SUSPENDED || current->outcome == CNOR_PROCESS_BLOCKED)
    {
        save_frame(frame);
    }
    return resume;
}

cnor_bool_t
cnor_x86_process_fault(cnor_uint32_t address, cnor_uint32_t status)
{
    if (!(status & CNOR_X86_FAULT_USER))
    {
        return CNOR_FALSE;
    }
    cnor_exception_reason_t reason =
        (status & CNOR_X86_FAULT_RESERVED)  ? CNOR_EXCEPTION_TRANSLATION_INVALID
        : (status & CNOR_X86_FAULT_PRESENT) ? CNOR_EXCEPTION_PROTECTION
                                            : CNOR_EXCEPTION_NOT_PRESENT;
    return cnor_process_fault(current, address, reason);
}
