/**
 * @file
 * @brief Copy the current date and time into checked user memory.
 */
#include "cnor/sys/user/clock.h"
#include "cnor/sys/user/clock/abi.h"
#include "cnor/sys/user/datetime.h"
#include "cnor/sys/user/datetime/abi.h"
#include "cnor/user/memory.h"
#include "lh/core/datetime.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_sys_user_clock_init(cnor_sys_user_clock_t *binding, const cnor_fs_clock_t *clock,
                         const cnor_user_memory_access_t *access)
{
    if (!binding || (clock && !clock->now) || !access || !access->pages || !access->write)
    {
        return lh_bool_false;
    }
    binding->clock = clock;
    binding->access = access;
    return lh_bool_true;
}

cnor_syscall_result_t
cnor_sys_user_clock_call(void *context, const cnor_syscall_request_t *request)
{
    const cnor_sys_user_clock_t *binding = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    lh_datetime_t now;
    lh_u8_t record[CNOR_SYS_USER_DATETIME_BYTES];
    if (!binding || !binding->access || !request)
    {
        return result;
    }
    if (request->number != CNOR_SYS_USER_CLOCK_NOW)
    {
        result.status = CNOR_SYSCALL_UNSUPPORTED;
        return result;
    }
    const cnor_user_memory_access_t *access = binding->access;
    if (!binding->clock || request->second ||
        !cnor_user_memory_validate(access->pages, request->first, sizeof(record), lh_bool_true))
    {
        return result;
    }
    if (!binding->clock->now(binding->clock->context, &now))
    {
        result.status = CNOR_SYSCALL_UNAVAILABLE;
        return result;
    }
    cnor_sys_user_datetime_pack(&now, record);
    if (cnor_user_memory_write(access->pages, access->write, access->context, request->first,
                               record, sizeof(record)))
    {
        result.status = CNOR_SYSCALL_OK;
    }
    return result;
}
