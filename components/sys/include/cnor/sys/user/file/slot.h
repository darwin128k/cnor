/**
 * @file
 * @brief Stable per-token VFS open storage, never copied while live.
 */
#ifndef CNOR_SYS_USER_FILE_SLOT_H
#define CNOR_SYS_USER_FILE_SLOT_H

#include "cnor/fs/vfs/file.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief One opaque file token and its kernel-owned native open binding.
 */
struct cnor_sys_user_file_slot
{
    /**
     * @brief Nonzero process-local token, zero when unused.
     */
    lh_u32_t token;
    /**
     * @brief Stable tracked native open file.
     */
    cnor_fs_vfs_file_t file;
};
/**
 * @brief Alias for one stable user file slot.
 */
typedef struct cnor_sys_user_file_slot cnor_sys_user_file_slot_t;

#endif /* CNOR_SYS_USER_FILE_SLOT_H */
