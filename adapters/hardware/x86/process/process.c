/**
 * @file
 * @brief Forward native x86 user traps through the portable process contract.
 */
#include "adapters/hardware/x86/process/process.h"
#include "adapters/hardware/x86/process/layout.h"
#include "adapters/hardware/x86/exception/layout.h"
#include "adapters/hardware/x86/interrupt/table.h"
#include <stddef.h>

/**
 * @brief Borrowed running user session on the single CPU.
 */
static cnor_process_session_t *current;

bool
cnor_x86_process_enter(cnor_process_session_t *session, uintptr_t entry, uintptr_t stack)
{
    if (!session || session->outcome != CNOR_PROCESS_RUNNING || current ||
        !cnor_x86_interrupt_user_gate(CNOR_X86_SYSCALL_VECTOR, cnor_x86_process_trap_entry))
    {
        return false;
    }
    current = session;
    cnor_x86_process_enter_native(entry, stack);
    current = NULL;
    return session->outcome != CNOR_PROCESS_RUNNING;
}

bool
cnor_x86_process_dispatch(uint32_t *frame)
{
    if (!current || !frame)
    {
        return false;
    }
    cnor_syscall_request_t request = {frame[CNOR_X86_CALL_NUMBER], frame[CNOR_X86_CALL_FIRST],
                                      frame[CNOR_X86_CALL_SECOND]};
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    bool resume = cnor_process_trap(current, &request, &result);
    frame[CNOR_X86_CALL_NUMBER] = result.status;
    frame[CNOR_X86_CALL_FIRST] = result.value;
    return resume;
}

bool
cnor_x86_process_fault(uint32_t address, uint32_t status)
{
    if (!(status & CNOR_X86_FAULT_USER))
    {
        return false;
    }
    cnor_exception_reason_t reason =
        (status & CNOR_X86_FAULT_RESERVED)  ? CNOR_EXCEPTION_TRANSLATION_INVALID
        : (status & CNOR_X86_FAULT_PRESENT) ? CNOR_EXCEPTION_PROTECTION
                                            : CNOR_EXCEPTION_NOT_PRESENT;
    return cnor_process_fault(current, address, reason);
}
