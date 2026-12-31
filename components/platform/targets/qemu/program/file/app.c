/**
 * @file
 * @brief User-side file operations with no native filesystem or hardware knowledge.
 */
#include "targets/qemu/program/file/app.h"
#include "targets/qemu/program/file/layout.h"
#include "targets/qemu/program/call.h"
#include "targets/qemu/program/layout.h"
#include "cnor/sys/user/file/abi.h"
#include "cnor/fs/mode.h"
#include "cnor/syscall/result.h"
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/addr/types.h"
#include "lh/bool.h"

/**
 * @brief Open one user-side path through the scalar gate.
 * @param[in] path Terminated user virtual path.
 * @param[in] mode Requested mode.
 * @param[out] token Output scalar token.
 * @return Common syscall status.
 */
static lh_uint32_t
open(const char *path, cnor_fs_mode_t mode, lh_uint32_t *token)
{
    return cnor_qemu_program_call(CNOR_SYS_USER_FILE_OPEN, (lh_uint32_t)(lh_uintptr_t)path, mode,
                                  token);
}

/**
 * @brief Invoke a bounded file transfer using a two-word user descriptor.
 * @param[in] operation Read or write syscall.
 * @param[in] token Live process-local file token.
 * @param[in] address User virtual buffer address.
 * @param[in] bytes Requested byte count.
 * @param[out] actual Scalar transfer count.
 * @return Common syscall status.
 */
static lh_uint32_t
transfer(lh_uint32_t operation, lh_uint32_t token, lh_uint32_t address, lh_uint32_t bytes,
         lh_uint32_t *actual)
{
    lh_uint32_t wire[] = {address, bytes};
    return cnor_qemu_program_call(operation, token, (lh_uint32_t)(lh_uintptr_t)wire, actual);
}

lh_bool_t
cnor_qemu_program_file_app(void)
{
    lh_uint32_t token, ignored, fresh;
    lh_uint8_t data[CNOR_QEMU_FILE_BYTES];
    for (lh_uint32_t i = 0; i < CNOR_QEMU_FILE_BYTES; ++i)
    {
        data[i] = (lh_uint8_t)(CNOR_QEMU_FILE_FIRST + i);
    }
    if (open(CNOR_QEMU_FILE_SECRET, CNOR_FS_READ, &ignored) != CNOR_SYSCALL_DENIED ||
        open(CNOR_QEMU_FILE_READONLY, CNOR_FS_WRITE, &ignored) != CNOR_SYSCALL_DENIED ||
        cnor_qemu_program_call(CNOR_SYS_USER_FILE_OPEN, LH_UINT32_MAX, CNOR_FS_READ, &ignored) !=
            CNOR_SYSCALL_DENIED ||
        open(CNOR_QEMU_FILE_READONLY, CNOR_FS_READ, &token) != CNOR_SYSCALL_OK ||
        transfer(CNOR_SYS_USER_FILE_WRITE, token, (lh_uint32_t)(lh_uintptr_t)data, sizeof(data),
                 &ignored) != CNOR_SYSCALL_DENIED ||
        cnor_qemu_program_call(CNOR_SYS_USER_FILE_CLOSE, token, 0, &ignored) != CNOR_SYSCALL_OK ||
        open(CNOR_QEMU_FILE_PATH, CNOR_FS_READ_WRITE, &token) != CNOR_SYSCALL_OK ||
        transfer(CNOR_SYS_USER_FILE_WRITE, token, (lh_uint32_t)(lh_uintptr_t)data, sizeof(data),
                 &ignored) != CNOR_SYSCALL_OK ||
        ignored != sizeof(data) ||
        cnor_qemu_program_call(CNOR_SYS_USER_FILE_SIZE, token, 0, &ignored) != CNOR_SYSCALL_OK ||
        ignored != sizeof(data) ||
        cnor_qemu_program_call(CNOR_SYS_USER_FILE_SEEK, token, 0, &ignored) != CNOR_SYSCALL_OK)
    {
        return LH_FALSE;
    }
    /* Reject read-only code and a wrapping user range without advancing the cursor. */
    if (transfer(CNOR_SYS_USER_FILE_READ, token, CNOR_QEMU_PROGRAM_CODE, sizeof(data), &ignored) !=
            CNOR_SYSCALL_DENIED ||
        transfer(CNOR_SYS_USER_FILE_READ, token, LH_UINT32_MAX - 1u, sizeof(data), &ignored) !=
            CNOR_SYSCALL_DENIED)
    {
        return LH_FALSE;
    }
    for (lh_uint32_t i = 0; i < CNOR_QEMU_FILE_BYTES; ++i)
    {
        data[i] = 0;
    }
    if (transfer(CNOR_SYS_USER_FILE_READ, token, (lh_uint32_t)(lh_uintptr_t)data, sizeof(data),
                 &ignored) != CNOR_SYSCALL_OK ||
        ignored != sizeof(data))
    {
        return LH_FALSE;
    }
    for (lh_uint32_t i = 0; i < CNOR_QEMU_FILE_BYTES; ++i)
    {
        if (data[i] != CNOR_QEMU_FILE_FIRST + i)
        {
            return LH_FALSE;
        }
    }
    if (transfer(CNOR_SYS_USER_FILE_READ, token, (lh_uint32_t)(lh_uintptr_t)data, sizeof(data),
                 &ignored) != CNOR_SYSCALL_OK ||
        ignored ||
        cnor_qemu_program_call(CNOR_SYS_USER_FILE_CLOSE, token, 0, &ignored) != CNOR_SYSCALL_OK ||
        open(CNOR_QEMU_FILE_PATH, CNOR_FS_READ, &fresh) != CNOR_SYSCALL_OK || fresh == token ||
        transfer(CNOR_SYS_USER_FILE_READ, token, (lh_uint32_t)(lh_uintptr_t)data, sizeof(data),
                 &ignored) != CNOR_SYSCALL_DENIED)
    {
        return LH_FALSE;
    }
    /* The fresh descriptor deliberately remains live until terminal detach. */
    return LH_TRUE;
}
