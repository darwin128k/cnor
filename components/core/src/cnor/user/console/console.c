/**
 * @file
 * @brief Move console bytes in bounded pieces through a kernel buffer.
 */
#include "cnor/user/console.h"
#include "cnor/user/console/abi.h"
#include "cnor/user/memory.h"
#include "cnor/scheduler.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_user_console_valid(const cnor_user_console_t *console)
{
    if (!console || !console->access || !console->access->pages)
    {
        return lh_bool_false;
    }
    return (!console->reader || (console->reader->read && console->readable && console->scheduler &&
                                 console->access->write)) &&
           (!console->writer || (console->writer->write && console->access->read));
}

/**
 * @brief Take available bytes into checked user memory.
 * @param[in] console Binding with a reader.
 * @param[in] address Untrusted buffer address.
 * @param[in] size Nonzero size of one piece.
 * @return Scalar status and byte count.
 */
static cnor_syscall_result_t
take(const cnor_user_console_t *console, lh_u32_t address, lh_usize_t size)
{
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    const cnor_user_memory_access_t *access = console->access;
    char data[CNOR_USER_CONSOLE_CHUNK];
    lh_usize_t actual = 0;
    if (!cnor_user_memory_validate(access->pages, address, size, lh_bool_true))
    {
        return result;
    }
    switch (console->reader->read(console->reader->context, data, size, &actual))
    {
    case CNOR_CONSOLE_READER_EMPTY:
        result.status = CNOR_SYSCALL_UNAVAILABLE;
        break;
    case CNOR_CONSOLE_READER_LOST:
        result.status = CNOR_SYSCALL_OK;
        break;
    case CNOR_CONSOLE_READER_DATA:
        if (actual && actual <= size &&
            cnor_user_memory_write(access->pages, access->write, access->context, address,
                                   (const lh_u8_t *)data, actual))
        {
            result.status = CNOR_SYSCALL_OK;
            result.value = (lh_u32_t)actual;
        }
        break;
    default:
        break;
    }
    return result;
}

cnor_syscall_result_t
cnor_user_console_call(void *context, const cnor_syscall_request_t *request)
{
    const cnor_user_console_t *console = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    if (!console || !request)
    {
        return result;
    }
    lh_usize_t size =
        request->second < CNOR_USER_CONSOLE_CHUNK ? request->second : CNOR_USER_CONSOLE_CHUNK;
    if (request->number == CNOR_USER_CONSOLE_READ)
    {
        return console->reader ? take(console, request->first, size) : result;
    }
    if (request->number == CNOR_USER_CONSOLE_WAIT)
    {
        if (!console->reader || request->first || request->second)
        {
            return result;
        }
        cnor_scheduler_wait_result_t wait =
            cnor_scheduler_wait(console->scheduler, console->readable);
        if (wait != CNOR_WAIT_ERROR)
        {
            result.status = CNOR_SYSCALL_OK;
            result.action = wait == CNOR_WAIT_BLOCKED ? CNOR_SYSCALL_BLOCK : CNOR_SYSCALL_RETURN;
        }
        return result;
    }
    if (request->number == CNOR_USER_CONSOLE_WRITE)
    {
        char data[CNOR_USER_CONSOLE_CHUNK];
        const cnor_user_memory_access_t *access = console->access;
        if (console->writer &&
            cnor_user_memory_read(access->pages, access->read, access->context, request->first,
                                  (lh_u8_t *)data, size) &&
            console->writer->write(console->writer->context, data, size))
        {
            result.status = CNOR_SYSCALL_OK;
            result.value = (lh_u32_t)size;
        }
        return result;
    }
    result.status = CNOR_SYSCALL_UNSUPPORTED;
    return result;
}
