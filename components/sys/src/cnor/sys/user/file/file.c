/**
 * @file
 * @brief File syscalls with explicit permissions, opaque tokens and checked copying.
 */
#include "cnor/sys/user/file.h"
#include "cnor/sys/user/file/abi.h"
#include "cnor/sys/user/path.h"
#include "cnor/user/memory/string.h"
#include "cnor/user/memory.h"
#include "cnor/fs/path.h"
#include "lh/core/bit/endian.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Validate one scalar file access mode.
 * @param[in] mode Requested numeric mode.
 * @return true for a supported access mode.
 */
static lh_bool_t
mode_valid(lh_u32_t mode)
{
    return mode == CNOR_FS_READ || mode == CNOR_FS_WRITE || mode == CNOR_FS_READ_WRITE;
}

lh_bool_t
cnor_sys_user_file_init(cnor_sys_user_file_t *table, cnor_fs_vfs_t *vfs,
                        const cnor_sys_user_file_grant_t *grants, lh_usize_t count,
                        cnor_sys_user_file_slot_t *slots, lh_usize_t capacity,
                        const cnor_sys_user_file_access_t *access)
{
    if (!table || !vfs || (!grants && count) || !slots || !capacity ||
        count > LH_USIZE_T_MAX / sizeof(*grants) || capacity > LH_USIZE_T_MAX / sizeof(*slots) ||
        !access || !access->pages || !access->read || !access->write || !access->scratch ||
        !access->capacity || access->capacity > LH_U32_T_MAX)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        const cnor_sys_user_file_grant_t *grant = &grants[i];
        if (!grant->path || *grant->path != '/' || !cnor_fs_path_valid(grant->path + 1) ||
            !mode_valid(grant->mode))
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            if (lh_str_ptr_equals(grant->path, grants[j].path, lh_bool_false))
            {
                return lh_bool_false;
            }
        }
    }
    table->vfs = vfs;
    table->grants = grants;
    table->grant_count = count;
    table->slots = slots;
    table->capacity = capacity;
    table->access = access;
    table->next = 1u;
    table->sealed = lh_bool_false;
    for (lh_usize_t i = 0; i < capacity; ++i)
    {
        slots[i].token = 0;
        slots[i].file.mount = lh_null;
    }
    return lh_bool_true;
}

/**
 * @brief Resolve a live nonzero token only in this process's namespace.
 * @param[in,out] table Initialized file table.
 * @param[in] token Untrusted scalar token.
 * @return Borrowed live slot or null.
 */
static cnor_sys_user_file_slot_t *
slot_of(cnor_sys_user_file_t *table, lh_u32_t token)
{
    if (token)
    {
        for (lh_usize_t i = 0; i < table->capacity; ++i)
        {
            if (table->slots[i].token == token)
            {
                return &table->slots[i];
            }
        }
    }
    return lh_null;
}

/**
 * @brief Check whether a grant covers a pathname.
 * @param[in] grant Trusted grant.
 * @param[in] path Copied file path.
 * @return true for the granted file or for a path below the granted directory.
 */
static lh_bool_t
covers(const cnor_sys_user_file_grant_t *grant, const char *path)
{
    return grant->below ? cnor_sys_user_path_below(grant->path, path)
                        : lh_str_ptr_equals(grant->path, path, lh_bool_false);
}

/**
 * @brief Check a pathname against the trusted access policy.
 * @param[in] table Initialized file table.
 * @param[in] path Copied canonical file path.
 * @param[in] mode Valid requested access.
 * @return true when explicitly authorized.
 */
static lh_bool_t
granted(const cnor_sys_user_file_t *table, const char *path, cnor_fs_mode_t mode)
{
    for (lh_usize_t i = 0; i < table->grant_count; ++i)
    {
        const cnor_sys_user_file_grant_t *grant = &table->grants[i];
        if ((grant->mode == CNOR_FS_READ_WRITE || grant->mode == mode) && covers(grant, path))
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Open one explicitly granted file and issue a never-reused token.
 * @param[in,out] table Initialized file table.
 * @param[in] address Untrusted pathname pointer.
 * @param[in] mode Untrusted scalar access mode.
 * @return Scalar status and token.
 */
static cnor_syscall_result_t
open_file(cnor_sys_user_file_t *table, lh_u32_t address, lh_u32_t mode)
{
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    char path[CNOR_SYS_USER_FILE_PATH_BYTES];
    if (!mode_valid(mode) ||
        !cnor_user_memory_string(table->access->pages, table->access->read, table->access->context,
                                 address, path, sizeof(path)) ||
        !granted(table, path, (cnor_fs_mode_t)mode))
    {
        return result;
    }
    result.status = CNOR_SYSCALL_UNAVAILABLE;
    if (!table->next)
    {
        return result;
    }
    for (lh_usize_t i = 0; i < table->capacity; ++i)
    {
        cnor_sys_user_file_slot_t *slot = &table->slots[i];
        if (!slot->token)
        {
            if (cnor_fs_vfs_open(table->vfs, path, (cnor_fs_mode_t)mode, &slot->file))
            {
                slot->token = table->next++;
                result.status = CNOR_SYSCALL_OK;
                result.value = slot->token;
            }
            break;
        }
    }
    return result;
}

/**
 * @brief Create or remove one explicitly granted path without opening it.
 * @param[in,out] table Initialized file table.
 * @param[in] address Untrusted pathname pointer.
 * @param[in] change Trusted VFS operation on the copied path.
 * @return Scalar status.
 */
static cnor_syscall_result_t
change_path(cnor_sys_user_file_t *table, lh_u32_t address,
            lh_bool_t (*change)(cnor_fs_vfs_t *vfs, const char *path))
{
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    char path[CNOR_SYS_USER_FILE_PATH_BYTES];
    if (cnor_user_memory_string(table->access->pages, table->access->read, table->access->context,
                                address, path, sizeof(path)) &&
        granted(table, path, CNOR_FS_WRITE))
    {
        result.status = change(table->vfs, path) ? CNOR_SYSCALL_OK : CNOR_SYSCALL_UNAVAILABLE;
    }
    return result;
}

/**
 * @brief Rename one entry between two explicitly granted paths.
 * @param[in,out] table Initialized file table.
 * @param[in] first Untrusted pointer to the present pathname.
 * @param[in] second Untrusted pointer to the new pathname.
 * @return Scalar status.
 */
static cnor_syscall_result_t
rename_path(cnor_sys_user_file_t *table, lh_u32_t first, lh_u32_t second)
{
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    const cnor_sys_user_file_access_t *access = table->access;
    char from[CNOR_SYS_USER_FILE_PATH_BYTES];
    char to[CNOR_SYS_USER_FILE_PATH_BYTES];
    /* The new path can allow more than the old one, so the old one must be readable as well. */
    if (cnor_user_memory_string(access->pages, access->read, access->context, first, from,
                                sizeof(from)) &&
        cnor_user_memory_string(access->pages, access->read, access->context, second, to,
                                sizeof(to)) &&
        granted(table, from, CNOR_FS_WRITE) && granted(table, from, CNOR_FS_READ) &&
        granted(table, to, CNOR_FS_WRITE))
    {
        result.status =
            cnor_fs_vfs_rename(table->vfs, from, to) ? CNOR_SYSCALL_OK : CNOR_SYSCALL_UNAVAILABLE;
    }
    return result;
}

/**
 * @brief Change the length of an open file by a bounded amount of kernel work.
 * @param[in,out] file Live VFS file.
 * @param[in] size Untrusted new length.
 * @return Scalar status.
 */
static cnor_syscall_result_t
resize_file(cnor_fs_vfs_file_t *file, lh_u32_t size)
{
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    lh_u64_t current;
    if (file->mode == CNOR_FS_READ || !cnor_fs_vfs_size(file, &current) ||
        (size > current && size - current > CNOR_SYS_USER_FILE_GROWTH_BYTES))
    {
        return result;
    }
    result.status = cnor_fs_vfs_resize(file, size) ? CNOR_SYSCALL_OK : CNOR_SYSCALL_UNAVAILABLE;
    return result;
}

/**
 * @brief Perform a bounded file transfer without supplying a user pointer to the VFS.
 * @param[in] access Trusted copy binding.
 * @param[in,out] file Live VFS file.
 * @param[in] argument Untrusted address of the fixed-size transfer descriptor.
 * @param[in] writing True to copy from user before writing; false to read then copy back.
 * @return Scalar status and actual byte count.
 */
static cnor_syscall_result_t
transfer(const cnor_sys_user_file_access_t *access, cnor_fs_vfs_file_t *file, lh_u32_t argument,
         lh_bool_t writing)
{
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    lh_u8_t wire[CNOR_SYS_USER_FILE_IO_BYTES];
    if (!cnor_user_memory_read(access->pages, access->read, access->context, argument, wire,
                               sizeof(wire)))
    {
        return result;
    }
    lh_u32_t address = lh_bit_unpack_le32(wire);
    lh_u32_t size = lh_bit_unpack_le32(wire + CNOR_SYS_USER_FILE_IO_BYTES / 2u);
    if (size > access->capacity ||
        (size && !cnor_user_memory_validate(access->pages, address, size, !writing)))
    {
        return result;
    }
    lh_usize_t actual;
    if (writing)
    {
        if ((size && !cnor_user_memory_read(access->pages, access->read, access->context, address,
                                            access->scratch, size)) ||
            !cnor_fs_vfs_write(file, access->scratch, size, &actual))
        {
            return result;
        }
    }
    else
    {
        lh_u64_t before;
        if (!cnor_fs_vfs_tell(file, &before) ||
            !cnor_fs_vfs_read(file, access->scratch, size, &actual))
        {
            return result;
        }
        if (actual && !cnor_user_memory_write(access->pages, access->write, access->context,
                                              address, access->scratch, actual))
        {
            /* The read cursor remains retryable after a native copy failure. */
            (void)cnor_fs_vfs_seek(file, before);
            return result;
        }
    }
    result.status = CNOR_SYSCALL_OK;
    result.value = (lh_u32_t)actual;
    return result;
}

/**
 * @brief Close one live native file before recycling its slot.
 * @param[in,out] slot Stable live or unused slot.
 * @return true once closed or already unused.
 */
static lh_bool_t
close_slot(cnor_sys_user_file_slot_t *slot)
{
    if (slot->token && !cnor_fs_vfs_close(&slot->file))
    {
        return lh_bool_false;
    }
    slot->token = 0;
    return lh_bool_true;
}

cnor_syscall_result_t
cnor_sys_user_file_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_sys_user_file_t *table = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    if (!table || !table->slots || table->sealed || !request)
    {
        return result;
    }
    switch (request->number)
    {
    case CNOR_SYS_USER_FILE_OPEN:
        return open_file(table, request->first, request->second);
    case CNOR_SYS_USER_FILE_CREATE:
        return request->second ? result : change_path(table, request->first, cnor_fs_vfs_create);
    case CNOR_SYS_USER_FILE_REMOVE:
        return request->second ? result : change_path(table, request->first, cnor_fs_vfs_remove);
    case CNOR_SYS_USER_FILE_MKDIR:
        return request->second ? result : change_path(table, request->first, cnor_fs_vfs_mkdir);
    case CNOR_SYS_USER_FILE_RENAME:
        return rename_path(table, request->first, request->second);
    default:
        break;
    }
    if (request->number < CNOR_SYS_USER_FILE_READ || request->number > CNOR_SYS_USER_FILE_RESIZE)
    {
        result.status = CNOR_SYSCALL_UNSUPPORTED;
        return result;
    }
    cnor_sys_user_file_slot_t *slot = slot_of(table, request->first);
    if (!slot)
    {
        return result;
    }
    switch (request->number)
    {
    case CNOR_SYS_USER_FILE_READ:
    case CNOR_SYS_USER_FILE_WRITE:
        return transfer(table->access, &slot->file, request->second,
                        request->number == CNOR_SYS_USER_FILE_WRITE);
    case CNOR_SYS_USER_FILE_SEEK:
        if (cnor_fs_vfs_seek(&slot->file, request->second))
        {
            result.status = CNOR_SYSCALL_OK;
        }
        break;
    case CNOR_SYS_USER_FILE_CLOSE:
        if (!request->second)
        {
            result.status = close_slot(slot) ? CNOR_SYSCALL_OK : CNOR_SYSCALL_UNAVAILABLE;
        }
        break;
    case CNOR_SYS_USER_FILE_RESIZE:
        return resize_file(&slot->file, request->second);
    case CNOR_SYS_USER_FILE_SIZE:
        if (!request->second)
        {
            lh_u64_t size;
            if (cnor_fs_vfs_size(&slot->file, &size) && size <= LH_U32_T_MAX)
            {
                result.status = CNOR_SYSCALL_OK;
                result.value = (lh_u32_t)size;
            }
            else
            {
                result.status = CNOR_SYSCALL_UNAVAILABLE;
            }
        }
        break;
    default:
        result.status = CNOR_SYSCALL_UNSUPPORTED;
        break;
    }
    return result;
}

lh_bool_t
cnor_sys_user_file_close_all(cnor_sys_user_file_t *table)
{
    if (!table || !table->slots)
    {
        return lh_bool_false;
    }
    table->sealed = lh_bool_true;
    lh_bool_t ok = lh_bool_true;
    for (lh_usize_t i = 0; i < table->capacity; ++i)
    {
        ok = close_slot(&table->slots[i]) && ok;
    }
    return ok;
}
