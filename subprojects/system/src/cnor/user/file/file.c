/**
 * @file
 * @brief File syscalls with explicit permissions, opaque tokens and checked copying.
 */
#include "cnor/user/file.h"
#include "cnor/user/file/abi.h"
#include "cnor/fs/path.h"
#include "cnor/text.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Validate one scalar file access mode.
 * @param[in] mode Requested numeric mode.
 * @return true for a supported access mode.
 */
static cnor_bool_t
mode_valid(cnor_uint32_t mode)
{
    return mode == CNOR_FS_READ || mode == CNOR_FS_WRITE || mode == CNOR_FS_READ_WRITE;
}

cnor_bool_t
cnor_user_file_init(cnor_user_file_t *table, cnor_vfs_t *vfs, const cnor_user_file_grant_t *grants,
                    cnor_size_t count, cnor_user_file_slot_t *slots, cnor_size_t capacity,
                    const cnor_user_file_access_t *access)
{
    if (!table || !vfs || (!grants && count) || !slots || !capacity ||
        count > CNOR_SIZE_MAX / sizeof(*grants) || capacity > CNOR_SIZE_MAX / sizeof(*slots) ||
        !access || !access->pages || !access->read || !access->write || !access->scratch ||
        !access->capacity || access->capacity > CNOR_UINT32_MAX)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        const cnor_user_file_grant_t *grant = &grants[i];
        if (!grant->path || *grant->path != '/' || !cnor_fs_path_valid(grant->path + 1) ||
            !mode_valid(grant->mode))
        {
            return CNOR_FALSE;
        }
        for (cnor_size_t j = 0; j < i; ++j)
        {
            if (cnor_text_equal(grant->path, grants[j].path))
            {
                return CNOR_FALSE;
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
    table->sealed = CNOR_FALSE;
    for (cnor_size_t i = 0; i < capacity; ++i)
    {
        slots[i].token = 0;
        slots[i].file.mount = CNOR_NULL;
    }
    return CNOR_TRUE;
}

/**
 * @brief Resolve a live nonzero token only in this process's namespace.
 * @param[in,out] table Initialized file table.
 * @param[in] token Untrusted scalar token.
 * @return Borrowed live slot or null.
 */
static cnor_user_file_slot_t *
slot_of(cnor_user_file_t *table, cnor_uint32_t token)
{
    if (token)
    {
        for (cnor_size_t i = 0; i < table->capacity; ++i)
        {
            if (table->slots[i].token == token)
            {
                return &table->slots[i];
            }
        }
    }
    return CNOR_NULL;
}

/**
 * @brief Read one bounded terminated pathname without accessing unchecked user pages.
 * @param[in] access Trusted copy binding.
 * @param[in] address Untrusted start address.
 * @param[out] path Writable buffer of CNOR_USER_FILE_PATH_BYTES bytes.
 * @return true only for a complete terminated pathname.
 */
static cnor_bool_t
copy_path(const cnor_user_file_access_t *access, cnor_uint32_t address, char *path)
{
    for (cnor_size_t i = 0; i < CNOR_USER_FILE_PATH_BYTES; ++i)
    {
        cnor_uint8_t byte;
        if (i > CNOR_UINT32_MAX - address ||
            !cnor_user_memory_read(access->pages, access->read, access->context,
                                   address + (cnor_uint32_t)i, &byte, sizeof(byte)))
        {
            return CNOR_FALSE;
        }
        path[i] = (char)byte;
        if (!byte)
        {
            return i != 0;
        }
    }
    return CNOR_FALSE;
}

/**
 * @brief Check an exact pathname against the trusted maximum access policy.
 * @param[in] table Initialized file table.
 * @param[in] path Copied canonical file path.
 * @param[in] mode Valid requested access.
 * @return true when explicitly authorized.
 */
static cnor_bool_t
granted(const cnor_user_file_t *table, const char *path, cnor_fs_mode_t mode)
{
    for (cnor_size_t i = 0; i < table->grant_count; ++i)
    {
        const cnor_user_file_grant_t *grant = &table->grants[i];
        if (cnor_text_equal(grant->path, path))
        {
            return grant->mode == CNOR_FS_READ_WRITE || grant->mode == mode;
        }
    }
    return CNOR_FALSE;
}

/**
 * @brief Open one explicitly granted file and issue a never-reused token.
 * @param[in,out] table Initialized file table.
 * @param[in] address Untrusted pathname pointer.
 * @param[in] mode Untrusted scalar access mode.
 * @return Scalar status and token.
 */
static cnor_syscall_result_t
open_file(cnor_user_file_t *table, cnor_uint32_t address, cnor_uint32_t mode)
{
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    char path[CNOR_USER_FILE_PATH_BYTES];
    if (!mode_valid(mode) || !copy_path(table->access, address, path) ||
        !granted(table, path, (cnor_fs_mode_t)mode))
    {
        return result;
    }
    result.status = CNOR_SYSCALL_UNAVAILABLE;
    if (!table->next)
    {
        return result;
    }
    for (cnor_size_t i = 0; i < table->capacity; ++i)
    {
        cnor_user_file_slot_t *slot = &table->slots[i];
        if (!slot->token)
        {
            if (cnor_vfs_open(table->vfs, path, (cnor_fs_mode_t)mode, &slot->file))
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
 * @brief Decode a little-endian 32-bit word from a checked wire buffer.
 * @param[in] bytes Four readable copied bytes.
 * @return Scalar word.
 */
static cnor_uint32_t
word(const cnor_uint8_t *bytes)
{
    return (cnor_uint32_t)bytes[0] | ((cnor_uint32_t)bytes[1] << 8u) |
           ((cnor_uint32_t)bytes[2] << 16u) | ((cnor_uint32_t)bytes[3] << 24u);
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
transfer(const cnor_user_file_access_t *access, cnor_vfs_file_t *file, cnor_uint32_t argument,
         cnor_bool_t writing)
{
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    cnor_uint8_t wire[CNOR_USER_FILE_IO_BYTES];
    if (!cnor_user_memory_read(access->pages, access->read, access->context, argument, wire,
                               sizeof(wire)))
    {
        return result;
    }
    cnor_uint32_t address = word(wire);
    cnor_uint32_t size = word(wire + CNOR_USER_FILE_IO_BYTES / 2u);
    if (size > access->capacity ||
        (size && !cnor_user_memory_validate(access->pages, address, size, !writing)))
    {
        return result;
    }
    cnor_size_t actual;
    if (writing)
    {
        if ((size && !cnor_user_memory_read(access->pages, access->read, access->context, address,
                                            access->scratch, size)) ||
            !cnor_vfs_write(file, access->scratch, size, &actual))
        {
            return result;
        }
    }
    else
    {
        cnor_uint64_t before;
        if (!cnor_vfs_tell(file, &before) || !cnor_vfs_read(file, access->scratch, size, &actual))
        {
            return result;
        }
        if (actual && !cnor_user_memory_write(access->pages, access->write, access->context,
                                              address, access->scratch, actual))
        {
            /* The read cursor remains retryable after a native copy failure. */
            (void)cnor_vfs_seek(file, before);
            return result;
        }
    }
    result.status = CNOR_SYSCALL_OK;
    result.value = (cnor_uint32_t)actual;
    return result;
}

/**
 * @brief Close one live native file before recycling its slot.
 * @param[in,out] slot Stable live or unused slot.
 * @return true once closed or already unused.
 */
static cnor_bool_t
close_slot(cnor_user_file_slot_t *slot)
{
    if (slot->token && !cnor_vfs_close(&slot->file))
    {
        return CNOR_FALSE;
    }
    slot->token = 0;
    return CNOR_TRUE;
}

cnor_syscall_result_t
cnor_user_file_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_user_file_t *table = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    if (!table || !table->slots || table->sealed || !request)
    {
        return result;
    }
    if (request->number == CNOR_USER_FILE_OPEN)
    {
        return open_file(table, request->first, request->second);
    }
    if (request->number < CNOR_USER_FILE_READ || request->number > CNOR_USER_FILE_SIZE)
    {
        result.status = CNOR_SYSCALL_UNSUPPORTED;
        return result;
    }
    cnor_user_file_slot_t *slot = slot_of(table, request->first);
    if (!slot)
    {
        return result;
    }
    switch (request->number)
    {
    case CNOR_USER_FILE_READ:
    case CNOR_USER_FILE_WRITE:
        return transfer(table->access, &slot->file, request->second,
                        request->number == CNOR_USER_FILE_WRITE);
    case CNOR_USER_FILE_SEEK:
        if (cnor_vfs_seek(&slot->file, request->second))
        {
            result.status = CNOR_SYSCALL_OK;
        }
        break;
    case CNOR_USER_FILE_CLOSE:
        if (!request->second)
        {
            result.status = close_slot(slot) ? CNOR_SYSCALL_OK : CNOR_SYSCALL_UNAVAILABLE;
        }
        break;
    case CNOR_USER_FILE_SIZE:
        if (!request->second)
        {
            cnor_uint64_t size;
            if (cnor_vfs_size(&slot->file, &size) && size <= CNOR_UINT32_MAX)
            {
                result.status = CNOR_SYSCALL_OK;
                result.value = (cnor_uint32_t)size;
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

cnor_bool_t
cnor_user_file_close_all(cnor_user_file_t *table)
{
    if (!table || !table->slots)
    {
        return CNOR_FALSE;
    }
    table->sealed = CNOR_TRUE;
    cnor_bool_t ok = CNOR_TRUE;
    for (cnor_size_t i = 0; i < table->capacity; ++i)
    {
        ok = close_slot(&table->slots[i]) && ok;
    }
    return ok;
}
