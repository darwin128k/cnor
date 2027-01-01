/**
 * @file
 * @brief Copy one directory entry at a time into checked user memory.
 */
#include "cnor/sys/user/directory.h"
#include "cnor/sys/user/directory/abi.h"
#include "cnor/sys/user/datetime.h"
#include "cnor/sys/user/path.h"
#include "cnor/user/memory.h"
#include "cnor/user/memory/string.h"
#include "cnor/fs/path.h"
#include "lh/core/bit/endian.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Size of one word in the user records, in bytes.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_WORD
#    define CNOR_SYS_USER_DIRECTORY_WORD 4u
#endif /* CNOR_SYS_USER_DIRECTORY_WORD */
/**
 * @brief Distance from the low to the high half of a file size, in bits.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_HALF_BITS
#    define CNOR_SYS_USER_DIRECTORY_HALF_BITS 32u
#endif /* CNOR_SYS_USER_DIRECTORY_HALF_BITS */

lh_bool_t
cnor_sys_user_directory_init(cnor_sys_user_directory_t *table, cnor_fs_vfs_t *vfs,
                             const cnor_sys_user_directory_grant_t *grants, lh_usize_t count,
                             const cnor_user_memory_access_t *access, cnor_fs_entry_t *entry)
{
    if (!table || !vfs || (!grants && count) || !access || !access->pages || !access->read ||
        !access->write || !entry)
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
    }
    table->vfs = vfs;
    table->grants = grants;
    table->count = count;
    table->access = access;
    table->entry = entry;
    return lh_bool_true;
}

/**
 * @brief Write the header and the terminated name of the scratch entry.
 * @param[in] table Binding with a filled scratch entry.
 * @param[in] address Untrusted buffer address.
 * @param[in] capacity Untrusted buffer size.
 * @return true if the whole record fits into permitted memory and was copied.
 */
static lh_bool_t
deliver(const cnor_sys_user_directory_t *table, lh_u32_t address, lh_u32_t capacity)
{
    const cnor_user_memory_access_t *access = table->access;
    const cnor_fs_entry_t *entry = table->entry;
    lh_usize_t size = CNOR_SYS_USER_DIRECTORY_HEADER_BYTES + entry->length + 1u;
    lh_u8_t header[CNOR_SYS_USER_DIRECTORY_HEADER_BYTES];
    if (size > capacity || !cnor_user_memory_validate(access->pages, address, size, lh_bool_true))
    {
        return lh_bool_false;
    }
    lh_bit_pack_le32(entry->metadata.kind == CNOR_FS_KIND_DIRECTORY
                         ? CNOR_SYS_USER_DIRECTORY_DIRECTORY
                         : CNOR_SYS_USER_DIRECTORY_FILE,
                     header);
    lh_bit_pack_le32((lh_u32_t)entry->metadata.size, header + CNOR_SYS_USER_DIRECTORY_WORD);
    lh_bit_pack_le32((lh_u32_t)(entry->metadata.size >> CNOR_SYS_USER_DIRECTORY_HALF_BITS),
                     header + CNOR_SYS_USER_DIRECTORY_WORD * 2u);
    cnor_sys_user_datetime_pack(&entry->metadata.written, header + CNOR_SYS_USER_DIRECTORY_WRITTEN);
    return cnor_user_memory_write(access->pages, access->write, access->context, address, header,
                                  sizeof(header)) &&
           cnor_user_memory_write(access->pages, access->write, access->context,
                                  address + (lh_u32_t)sizeof(header), (const lh_u8_t *)entry->name,
                                  entry->length + 1u);
}

cnor_syscall_result_t
cnor_sys_user_directory_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_sys_user_directory_t *table = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    char path[CNOR_SYS_USER_DIRECTORY_PATH_BYTES];
    lh_u8_t wire[CNOR_SYS_USER_DIRECTORY_REQUEST_BYTES];
    if (!table || !table->access || !request)
    {
        return result;
    }
    if (request->number != CNOR_SYS_USER_DIRECTORY_READ)
    {
        result.status = CNOR_SYSCALL_UNSUPPORTED;
        return result;
    }
    const cnor_user_memory_access_t *access = table->access;
    if (!cnor_user_memory_string(access->pages, access->read, access->context, request->first, path,
                                 sizeof(path)) ||
        !cnor_user_memory_read(access->pages, access->read, access->context, request->second, wire,
                               sizeof(wire)))
    {
        return result;
    }
    for (lh_usize_t i = 0; i < table->count; ++i)
    {
        const cnor_sys_user_directory_grant_t *grant = &table->grants[i];
        if (!lh_str_ptr_equals(grant->path, path, lh_bool_false) &&
            !(grant->below && cnor_sys_user_path_below(grant->path, path)))
        {
            continue;
        }
        if (!cnor_fs_vfs_readdir(table->vfs, path, lh_bit_unpack_le32(wire), table->entry))
        {
            result.status = CNOR_SYSCALL_UNAVAILABLE;
        }
        else if (table->entry->length < sizeof(table->entry->name) &&
                 deliver(table, lh_bit_unpack_le32(wire + CNOR_SYS_USER_DIRECTORY_WORD),
                         lh_bit_unpack_le32(wire + CNOR_SYS_USER_DIRECTORY_WORD * 2u)))
        {
            result.status = CNOR_SYSCALL_OK;
            result.value = (lh_u32_t)table->entry->length;
        }
        break;
    }
    return result;
}
