/**
 * @file
 * @brief Forward native x86 user traps through the portable process contract.
 */
#include "adapters/hardware/x86/process/process.h"
#include "adapters/hardware/x86/process/layout.h"
#include "adapters/hardware/x86/exception/layout.h"
#include "adapters/hardware/x86/interrupt/table.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Borrowed running user session on the single CPU.
 */
static cnor_process_session_t *current;

lh_bool_t
cnor_x86_process_enter(cnor_process_session_t *session, lh_uaddr_t entry, lh_uaddr_t stack,
                       lh_bool_t resume)
{
    if (!session || session->outcome != CNOR_PROCESS_RUNNING || current ||
        !cnor_x86_interrupt_user_gate(CNOR_X86_SYSCALL_VECTOR, cnor_x86_process_trap_entry))
    {
        return lh_bool_false;
    }
    cnor_x86_process_context_t *context = session->image->continuation;
    if (!context)
    {
        return lh_bool_false;
    }
    if (!resume)
    {
        for (lh_usize_t i = 0; i < CNOR_X86_PROCESS_WORDS; ++i)
        {
            context->words[i] = 0;
        }
        context->words[CNOR_X86_PROCESS_PC] = (lh_u32_t)entry;
        context->words[CNOR_X86_PROCESS_SP] = (lh_u32_t)stack;
        context->words[CNOR_X86_PROCESS_FLAGS] =
            session->image->interrupt ? CNOR_X86_PROCESS_IRQ_FLAGS : CNOR_X86_PROCESS_USER_FLAGS;
        context->words[CNOR_X86_PROCESS_CS] = CNOR_X86_PROCESS_USER_CS;
        context->words[CNOR_X86_PROCESS_SS] = CNOR_X86_PROCESS_USER_SS;
    }
    current = session;
    cnor_x86_process_enter_native(context->words);
    current = lh_null;
    return session->outcome != CNOR_PROCESS_RUNNING;
}

/**
 * @brief Retain the native register image before freeing the trusted trap stack.
 * @param[in] frame Current native saved register frame.
 */
static void
save_frame(const lh_u32_t *frame)
{
    cnor_x86_process_context_t *context = current->image->continuation;
    for (lh_usize_t i = 0; i < CNOR_X86_PROCESS_WORDS; ++i)
    {
        context->words[i] = frame[i];
    }
}

lh_bool_t
cnor_x86_process_interrupt(lh_u32_t *frame)
{
    if (!frame || !cnor_process_interrupt(current))
    {
        return lh_bool_false;
    }
    save_frame(frame);
    return lh_bool_true;
}

lh_bool_t
cnor_x86_process_dispatch(lh_u32_t *frame)
{
    if (!current || !frame)
    {
        return lh_bool_false;
    }
    cnor_syscall_request_t request = {frame[CNOR_X86_CALL_NUMBER], frame[CNOR_X86_CALL_FIRST],
                                      frame[CNOR_X86_CALL_SECOND]};
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    lh_bool_t resume = cnor_process_trap(current, &request, &result);
    frame[CNOR_X86_CALL_NUMBER] = result.status;
    frame[CNOR_X86_CALL_FIRST] = result.value;
    if (current->outcome == CNOR_PROCESS_SUSPENDED || current->outcome == CNOR_PROCESS_BLOCKED)
    {
        save_frame(frame);
    }
    return resume;
}

lh_bool_t
cnor_x86_process_fault(lh_u32_t address, lh_u32_t status)
{
    if (!(status & CNOR_X86_FAULT_USER))
    {
        return lh_bool_false;
    }
    cnor_exception_reason_t reason =
        (status & CNOR_X86_FAULT_RESERVED)  ? CNOR_EXCEPTION_TRANSLATION_INVALID
        : (status & CNOR_X86_FAULT_PRESENT) ? CNOR_EXCEPTION_PROTECTION
                                            : CNOR_EXCEPTION_NOT_PRESENT;
    return cnor_process_fault(current, address, reason);
}
