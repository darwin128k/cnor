/**
 * @file
 * @brief Validate and dispatch scalar calls through a borrowed immutable table.
 */
#include "cnor/syscall.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_syscall_init(cnor_syscall_t *calls, const cnor_syscall_entry_t *entries, cnor_size_t count)
{
    if (!calls || (count && !entries))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        if (!entries[i].handler)
        {
            return CNOR_FALSE;
        }
        for (cnor_size_t j = 0; j < i; ++j)
        {
            if (entries[i].number == entries[j].number)
            {
                return CNOR_FALSE;
            }
        }
    }
    calls->entries = entries;
    calls->count = count;
    calls->dispatching = CNOR_FALSE;
    return CNOR_TRUE;
}

cnor_syscall_result_t
cnor_syscall_dispatch(cnor_syscall_t *calls, void *context, const cnor_syscall_request_t *request)
{
    cnor_syscall_result_t denied = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    cnor_syscall_result_t unsupported = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_UNSUPPORTED, 0};
    if (!calls || !request || calls->dispatching)
    {
        return denied;
    }
    for (cnor_size_t i = 0; i < calls->count; ++i)
    {
        if (calls->entries[i].number == request->number)
        {
            calls->dispatching = CNOR_TRUE;
            cnor_syscall_result_t result = calls->entries[i].handler(context, request);
            calls->dispatching = CNOR_FALSE;
            if ((result.action != CNOR_SYSCALL_RETURN && result.action != CNOR_SYSCALL_EXIT &&
                 result.action != CNOR_SYSCALL_YIELD && result.action != CNOR_SYSCALL_BLOCK) ||
                (unsigned)result.status > CNOR_SYSCALL_UNAVAILABLE)
            {
                return denied;
            }
            return result;
        }
    }
    return unsupported;
}
