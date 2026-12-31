/**
 * @file
 * @brief Validate user entry and stack, bind a trusted caller and restore selection.
 */
#include "cnor/process.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_bool_t
cnor_process_init(cnor_process_session_t *session)
{
    if (!session)
    {
        return lh_bool_false;
    }
    session->image = lh_null;
    session->calls = lh_null;
    session->outcome = CNOR_PROCESS_IDLE;
    session->exit_code = 0;
    session->fault_address = 0;
    session->fault_reason = CNOR_EXCEPTION_REASON_NONE;
    return lh_bool_true;
}

lh_bool_t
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
        return lh_bool_false;
    }
    void *previous = cpu->active;
    if (!cnor_space_select(cpu, image->native))
    {
        return lh_bool_false;
    }
    lh_bool_t resume =
        session->outcome == CNOR_PROCESS_SUSPENDED || session->outcome == CNOR_PROCESS_BLOCKED;
    if (!resume)
    {
        (void)cnor_process_init(session);
    }
    session->image = image;
    session->calls = calls;
    session->outcome = CNOR_PROCESS_RUNNING;
    lh_bool_t entered = enter(session, image->entry, image->stack, resume);
    lh_bool_t restored = cnor_space_select(cpu, previous);
    lh_bool_t valid =
        entered && restored &&
        (session->outcome == CNOR_PROCESS_EXITED || session->outcome == CNOR_PROCESS_FAULTED ||
         session->outcome == CNOR_PROCESS_SUSPENDED || session->outcome == CNOR_PROCESS_BLOCKED);
    if (!valid)
    {
        session->outcome = CNOR_PROCESS_IDLE;
    }
    if (session->outcome != CNOR_PROCESS_SUSPENDED && session->outcome != CNOR_PROCESS_BLOCKED)
    {
        session->image = lh_null;
        session->calls = lh_null;
    }
    return valid;
}

lh_bool_t
cnor_process_trap(cnor_process_session_t *session, const cnor_syscall_request_t *request,
                  cnor_syscall_result_t *result)
{
    if (!session || session->outcome != CNOR_PROCESS_RUNNING || !request || !result)
    {
        return lh_bool_false;
    }
    *result = cnor_syscall_dispatch(session->calls, session->image->context, request);
    if (result->action == CNOR_SYSCALL_EXIT)
    {
        session->outcome = CNOR_PROCESS_EXITED;
        session->exit_code = result->value;
        return lh_bool_false;
    }
    if (result->action == CNOR_SYSCALL_YIELD || result->action == CNOR_SYSCALL_BLOCK)
    {
        session->outcome =
            result->action == CNOR_SYSCALL_YIELD ? CNOR_PROCESS_SUSPENDED : CNOR_PROCESS_BLOCKED;
        return lh_bool_false;
    }
    return lh_bool_true;
}

lh_bool_t
cnor_process_interrupt(cnor_process_session_t *session)
{
    if (!session || session->outcome != CNOR_PROCESS_RUNNING || !session->image ||
        !session->image->interrupt || !session->image->interrupt(session->image->interrupt_context))
    {
        return lh_bool_false;
    }
    session->outcome = CNOR_PROCESS_SUSPENDED;
    return lh_bool_true;
}

lh_bool_t
cnor_process_fault(cnor_process_session_t *session, lh_u64_t address,
                   cnor_exception_reason_t reason)
{
    if (!session || session->outcome != CNOR_PROCESS_RUNNING ||
        reason < CNOR_EXCEPTION_NOT_PRESENT || reason > CNOR_EXCEPTION_TRANSLATION_INVALID)
    {
        return lh_bool_false;
    }
    session->outcome = CNOR_PROCESS_FAULTED;
    session->fault_address = address;
    session->fault_reason = reason;
    return lh_bool_true;
}
