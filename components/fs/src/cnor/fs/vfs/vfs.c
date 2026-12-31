/**
 * @file
 * @brief Independent VFS namespace and tracked file lifetime.
 */
#include "cnor/fs/vfs.h"
#include "cnor/fs/path.h"
#include "lh/text.h"
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include "lh/bool.h"
#include "lh/null.h"

lh_bool_t
cnor_fs_vfs_init(cnor_fs_vfs_t *vfs, cnor_fs_vfs_mount_t **mounts, lh_size_t capacity)
{
    if (!vfs || !mounts || !capacity || capacity > LH_SIZE_MAX / sizeof(*mounts))
    {
        return LH_FALSE;
    }
    vfs->mounts = mounts;
    vfs->capacity = capacity;
    vfs->count = 0;
    vfs->files = LH_NULL;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_vfs_mount(cnor_fs_vfs_t *vfs, cnor_fs_vfs_mount_t *mount, const char *name,
                  const cnor_fs_t *fs)
{
    if (!vfs || !vfs->mounts || !mount || mount->owner || vfs->count == vfs->capacity ||
        !cnor_fs_path_valid(name) || !fs || !fs->open || !fs->read || !fs->size || !fs->close)
    {
        return LH_FALSE;
    }
    for (const char *p = name; *p; ++p)
    {
        if (*p == '/')
        {
            return LH_FALSE;
        }
    }
    for (lh_size_t i = 0; i < vfs->count; ++i)
    {
        if (lh_text_equal(vfs->mounts[i]->name, name) || vfs->mounts[i] == mount)
        {
            return LH_FALSE;
        }
    }
    mount->owner = vfs;
    mount->name = name;
    mount->fs = fs;
    vfs->mounts[vfs->count++] = mount;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_vfs_unmount(cnor_fs_vfs_mount_t *mount)
{
    if (!mount || !mount->owner)
    {
        return LH_FALSE;
    }
    cnor_fs_vfs_t *vfs = mount->owner;
    for (const cnor_fs_vfs_file_t *file = vfs->files; file; file = file->next)
    {
        if (file->mount == mount)
        {
            return LH_FALSE;
        }
    }
    for (lh_size_t i = 0; i < vfs->count; ++i)
    {
        if (vfs->mounts[i] == mount)
        {
            --vfs->count;
            for (lh_size_t j = i; j < vfs->count; ++j)
            {
                vfs->mounts[j] = vfs->mounts[j + 1u];
            }
            vfs->mounts[vfs->count] = LH_NULL;
            mount->owner = LH_NULL;
            mount->name = LH_NULL;
            mount->fs = LH_NULL;
            return LH_TRUE;
        }
    }
    return LH_FALSE;
}

/**
 * @brief Compare a mount name to the first component and return the remaining file path.
 * @param[in] name Borrowed nonempty mount name.
 * @param[in] path Canonical path without its leading slash.
 * @return Relative file path on exact first-component match, null otherwise.
 *
 * The volume root is reported as an empty relative path.
 */
static const char *
relative(const char *name, const char *path)
{
    while (*name && *name == *path)
    {
        ++name;
        ++path;
    }
    if (*name)
    {
        return LH_NULL;
    }
    if (!*path)
    {
        return path;
    }
    return path[0] == '/' ? path + 1 : LH_NULL;
}

/**
 * @brief Verify a stable open-file pointer is actually tracked by its owner.
 * @param[in] file Caller-owned open-file storage.
 * @return true for an actual live file, false for copied or closed storage.
 */
static lh_bool_t
tracked(const cnor_fs_vfs_file_t *file)
{
    if (!file || !file->mount || !file->mount->owner)
    {
        return LH_FALSE;
    }
    for (const cnor_fs_vfs_file_t *entry = file->mount->owner->files; entry; entry = entry->next)
    {
        if (entry == file)
        {
            return LH_TRUE;
        }
    }
    return LH_FALSE;
}

lh_bool_t
cnor_fs_vfs_open(cnor_fs_vfs_t *vfs, const char *path, cnor_fs_mode_t mode,
                 cnor_fs_vfs_file_t *file)
{
    if (!vfs || !vfs->mounts || !file || file->mount || !path || *path != '/' ||
        !cnor_fs_path_valid(path + 1) ||
        (mode != CNOR_FS_READ && mode != CNOR_FS_WRITE && mode != CNOR_FS_READ_WRITE))
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < vfs->count; ++i)
    {
        cnor_fs_vfs_mount_t *mount = vfs->mounts[i];
        const char *name = relative(mount->name, path + 1);
        if (name)
        {
            lh_uint32_t cookie = 0;
            if ((mode != CNOR_FS_READ && !mount->fs->write) ||
                !mount->fs->open(mount->fs->context, name, mode, &cookie) || !cookie)
            {
                return LH_FALSE;
            }
            file->mount = mount;
            file->cookie = cookie;
            file->position = 0;
            file->mode = mode;
            file->next = vfs->files;
            vfs->files = file;
            return LH_TRUE;
        }
    }
    return LH_FALSE;
}

lh_bool_t
cnor_fs_vfs_close(cnor_fs_vfs_file_t *file)
{
    if (!tracked(file))
    {
        return LH_FALSE;
    }
    const cnor_fs_t *fs = file->mount->fs;
    if (!fs->close(fs->context, file->cookie))
    {
        return LH_FALSE;
    }
    cnor_fs_vfs_file_t **link = &file->mount->owner->files;
    while (*link != file)
    {
        link = &(*link)->next;
    }
    *link = file->next;
    file->mount = LH_NULL;
    file->next = LH_NULL;
    file->cookie = 0;
    file->position = 0;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_vfs_read(cnor_fs_vfs_file_t *file, lh_uint8_t *data, lh_size_t size, lh_size_t *actual)
{
    if (!tracked(file) || file->mode == CNOR_FS_WRITE || !actual || (size && !data) ||
        size > LH_UINT64_MAX - file->position)
    {
        return LH_FALSE;
    }
    lh_size_t transferred = 0;
    const cnor_fs_t *fs = file->mount->fs;
    if (size && (!fs->read(fs->context, file->cookie, file->position, data, size, &transferred) ||
                 transferred > size))
    {
        return LH_FALSE;
    }
    file->position += transferred;
    *actual = transferred;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_vfs_write(cnor_fs_vfs_file_t *file, const lh_uint8_t *data, lh_size_t size,
                  lh_size_t *actual)
{
    if (!tracked(file) || file->mode == CNOR_FS_READ || !actual || (size && !data) ||
        size > LH_UINT64_MAX - file->position)
    {
        return LH_FALSE;
    }
    lh_size_t transferred = 0;
    const cnor_fs_t *fs = file->mount->fs;
    if (!fs->write ||
        (size && (!fs->write(fs->context, file->cookie, file->position, data, size, &transferred) ||
                  transferred > size)))
    {
        return LH_FALSE;
    }
    file->position += transferred;
    *actual = transferred;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_vfs_seek(cnor_fs_vfs_file_t *file, lh_uint64_t offset)
{
    if (!tracked(file))
    {
        return LH_FALSE;
    }
    file->position = offset;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_vfs_tell(const cnor_fs_vfs_file_t *file, lh_uint64_t *offset)
{
    if (!tracked(file) || !offset)
    {
        return LH_FALSE;
    }
    *offset = file->position;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_vfs_size(const cnor_fs_vfs_file_t *file, lh_uint64_t *bytes)
{
    if (!tracked(file) || !bytes)
    {
        return LH_FALSE;
    }
    const cnor_fs_t *fs = file->mount->fs;
    lh_uint64_t current;
    if (!fs->size(fs->context, file->cookie, &current))
    {
        return LH_FALSE;
    }
    *bytes = current;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_vfs_stat(cnor_fs_vfs_t *vfs, const char *path, cnor_fs_metadata_t *metadata)
{
    if (!vfs || !vfs->mounts || !metadata || !path || *path != '/' || !cnor_fs_path_valid(path + 1))
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < vfs->count; ++i)
    {
        cnor_fs_vfs_mount_t *mount = vfs->mounts[i];
        const char *name = relative(mount->name, path + 1);
        if (name)
        {
            const cnor_fs_t *fs = mount->fs;
            return fs->stat && fs->stat(fs->context, name, metadata);
        }
    }
    return LH_FALSE;
}

lh_bool_t
cnor_fs_vfs_readdir(cnor_fs_vfs_t *vfs, const char *path, lh_size_t index, cnor_fs_entry_t *entry)
{
    if (!vfs || !vfs->mounts || !entry || !path || *path != '/' || !cnor_fs_path_valid(path + 1))
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < vfs->count; ++i)
    {
        cnor_fs_vfs_mount_t *mount = vfs->mounts[i];
        const char *name = relative(mount->name, path + 1);
        if (name)
        {
            const cnor_fs_t *fs = mount->fs;
            return fs->readdir && fs->readdir(fs->context, name, index, entry);
        }
    }
    return LH_FALSE;
}
