/**
 * @file
 * @brief Validate user entry and stack, bind a trusted caller and restore selection.
 */
#include "cnor/process.h"

bool
cnor_process_init(cnor_process_session_t *session)
{
    if (!session)
    {
        return false;
    }
    session->image = NULL;
    session->calls = NULL;
    session->outcome = CNOR_PROCESS_IDLE;
    session->exit_code = 0;
    session->fault_address = 0;
    session->fault_reason = CNOR_EXCEPTION_REASON_NONE;
    return true;
}

bool
cnor_process_run(cnor_process_session_t *session, cnor_space_t *cpu,
                 const cnor_process_image_t *image, cnor_syscall_t *calls,
                 cnor_process_enter_fn_t enter)
{
    cnor_virtual_mapping_t entry, stack;
    if (!session || session->outcome == CNOR_PROCESS_RUNNING ||
        session->outcome == CNOR_PROCESS_CANCELLED || !cpu || !image || !image->native ||
        !image->continuation ||
        ((session->outcome == CNOR_PROCESS_SUSPENDED || session->outcome == CNOR_PROCESS_BLOCKED) &&
         (session->image != image || session->calls != calls)) ||
        !image->entry || !image->stack || !calls || !enter ||
        !cnor_virtual_lookup(image->space, image->entry, &entry) || !entry.user || entry.writable ||
        !cnor_virtual_lookup(image->space, image->stack - 1u, &stack) || !stack.user ||
        !stack.writable)
    {
        return false;
    }
    void *previous = cpu->active;
    if (!cnor_space_select(cpu, image->native))
    {
        return false;
    }
    bool resume =
        session->outcome == CNOR_PROCESS_SUSPENDED || session->outcome == CNOR_PROCESS_BLOCKED;
    if (!resume)
    {
        (void)cnor_process_init(session);
    }
    session->image = image;
    session->calls = calls;
    session->outcome = CNOR_PROCESS_RUNNING;
    bool entered = enter(session, image->entry, image->stack, resume);
    bool restored = cnor_space_select(cpu, previous);
    bool valid =
        entered && restored &&
        (session->outcome == CNOR_PROCESS_EXITED || session->outcome == CNOR_PROCESS_FAULTED ||
         session->outcome == CNOR_PROCESS_SUSPENDED || session->outcome == CNOR_PROCESS_BLOCKED);
    if (!valid)
    {
        session->outcome = CNOR_PROCESS_IDLE;
    }
    if (session->outcome != CNOR_PROCESS_SUSPENDED && session->outcome != CNOR_PROCESS_BLOCKED)
    {
        session->image = NULL;
        session->calls = NULL;
    }
    return valid;
}

bool
cnor_process_trap(cnor_process_session_t *session, const cnor_syscall_request_t *request,
                  cnor_syscall_result_t *result)
{
    if (!session || session->outcome != CNOR_PROCESS_RUNNING || !request || !result)
    {
        return false;
    }
    *result = cnor_syscall_dispatch(session->calls, session->image->context, request);
    if (result->action == CNOR_SYSCALL_EXIT)
    {
        session->outcome = CNOR_PROCESS_EXITED;
        session->exit_code = result->value;
        return false;
    }
    if (result->action == CNOR_SYSCALL_YIELD || result->action == CNOR_SYSCALL_BLOCK)
    {
        session->outcome =
            result->action == CNOR_SYSCALL_YIELD ? CNOR_PROCESS_SUSPENDED : CNOR_PROCESS_BLOCKED;
        return false;
    }
    return true;
}

bool
cnor_process_interrupt(cnor_process_session_t *session)
{
    if (!session || session->outcome != CNOR_PROCESS_RUNNING || !session->image ||
        !session->image->interrupt || !session->image->interrupt(session->image->interrupt_context))
    {
        return false;
    }
    session->outcome = CNOR_PROCESS_SUSPENDED;
    return true;
}

bool
cnor_process_fault(cnor_process_session_t *session, uint64_t address,
                   cnor_exception_reason_t reason)
{
    if (!session || session->outcome != CNOR_PROCESS_RUNNING ||
        reason < CNOR_EXCEPTION_NOT_PRESENT || reason > CNOR_EXCEPTION_TRANSLATION_INVALID)
    {
        return false;
    }
    session->outcome = CNOR_PROCESS_FAULTED;
    session->fault_address = address;
    session->fault_reason = reason;
    return true;
}
