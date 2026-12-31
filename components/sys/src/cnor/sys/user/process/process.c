/**
 * @file
 * @brief Launch system calls over exact pathname permissions and opaque tokens.
 */
#include "cnor/sys/user/process.h"
#include "cnor/sys/user/process/abi.h"
#include "cnor/sys/process/launch.h"
#include "cnor/user/memory/string.h"
#include "cnor/fs/path.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_bool_t
cnor_sys_user_process_init(cnor_sys_user_process_t *table, cnor_sys_process_launch_t *launch,
                           const cnor_sys_user_process_grant_t *grants, lh_usize_t count,
                           const cnor_process_pages_t *pages, cnor_user_read_fn_t read,
                           void *context)
{
    if (!table || !launch || (!grants && count) || count > LH_USIZE_T_MAX / sizeof(*grants) ||
        !pages || !read)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        const char *path = grants[i].path;
        if (!path || *path != '/' || !cnor_fs_path_valid(path + 1))
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            if (lh_str_ptr_equals(path, grants[j].path, lh_bool_false))
            {
                return lh_bool_false;
            }
        }
    }
    table->launch = launch;
    table->grants = grants;
    table->count = count;
    table->pages = pages;
    table->read = read;
    table->context = context;
    table->sealed = lh_bool_false;
    return lh_bool_true;
}

/**
 * @brief Request one explicitly permitted program.
 * @param[in,out] table Initialized binding.
 * @param[in] address Untrusted pathname address.
 * @return Scalar status and token.
 */
static cnor_syscall_result_t
run(cnor_sys_user_process_t *table, lh_u32_t address)
{
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    char path[CNOR_SYS_USER_PROCESS_PATH_BYTES];
    if (!cnor_user_memory_string(table->pages, table->read, table->context, address, path,
                                 sizeof(path)))
    {
        return result;
    }
    for (lh_usize_t i = 0; i < table->count; ++i)
    {
        const cnor_sys_user_process_grant_t *grant = &table->grants[i];
        if (lh_str_ptr_equals(grant->path, path, lh_bool_false))
        {
            /* The request keeps the trusted path, never the copy of the user one. */
            result.value =
                cnor_sys_process_launch_request(table->launch, table, grant->path, grant->rights);
            result.status = result.value ? CNOR_SYSCALL_OK : CNOR_SYSCALL_UNAVAILABLE;
            break;
        }
    }
    return result;
}

/**
 * @brief Translate a launcher state into its ABI value.
 * @param[in] status State of a job in use.
 * @return Scalar state value.
 */
static lh_u32_t
state_of(cnor_sys_process_launch_status_t status)
{
    switch (status)
    {
    case CNOR_SYS_PROCESS_LAUNCH_REQUESTED:
    case CNOR_SYS_PROCESS_LAUNCH_LIVE:
        return CNOR_SYS_USER_PROCESS_LIVE;
    case CNOR_SYS_PROCESS_LAUNCH_EXITED:
        return CNOR_SYS_USER_PROCESS_EXITED;
    case CNOR_SYS_PROCESS_LAUNCH_FAULTED:
        return CNOR_SYS_USER_PROCESS_FAULTED;
    case CNOR_SYS_PROCESS_LAUNCH_CANCELLED:
        return CNOR_SYS_USER_PROCESS_CANCELLED;
    default:
        return CNOR_SYS_USER_PROCESS_FAILED;
    }
}

cnor_syscall_result_t
cnor_sys_user_process_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_sys_user_process_t *table = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    if (!table || !table->launch || table->sealed || !request)
    {
        return result;
    }
    if (request->number < CNOR_SYS_USER_PROCESS_RUN ||
        request->number > CNOR_SYS_USER_PROCESS_COLLECT)
    {
        result.status = CNOR_SYSCALL_UNSUPPORTED;
        return result;
    }
    if (request->second)
    {
        return result;
    }
    if (request->number == CNOR_SYS_USER_PROCESS_RUN)
    {
        return run(table, request->first);
    }
    const cnor_sys_process_launch_job_t *job =
        cnor_sys_process_launch_find(table->launch, table, request->first);
    if (!job)
    {
        return result;
    }
    if (request->number == CNOR_SYS_USER_PROCESS_WAIT)
    {
        cnor_scheduler_wait_result_t wait =
            cnor_sys_process_launch_wait(table->launch, table, request->first);
        if (wait != CNOR_WAIT_ERROR)
        {
            result.status = CNOR_SYSCALL_OK;
            result.action = wait == CNOR_WAIT_BLOCKED ? CNOR_SYSCALL_BLOCK : CNOR_SYSCALL_RETURN;
        }
    }
    else if (request->number == CNOR_SYS_USER_PROCESS_STATUS)
    {
        result.status = CNOR_SYSCALL_OK;
        result.value = state_of(job->status);
    }
    else
    {
        lh_u32_t code = job->code;
        if (cnor_sys_process_launch_forget(table->launch, table, request->first))
        {
            result.status = CNOR_SYSCALL_OK;
            result.value = code;
        }
        else
        {
            result.status = CNOR_SYSCALL_UNAVAILABLE;
        }
    }
    return result;
}

lh_bool_t
cnor_sys_user_process_close_all(cnor_sys_user_process_t *table)
{
    if (!table || !table->launch)
    {
        return lh_bool_false;
    }
    table->sealed = lh_bool_true;
    return cnor_sys_process_launch_abandon(table->launch, table);
}
