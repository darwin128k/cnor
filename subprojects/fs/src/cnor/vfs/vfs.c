/**
 * @file
 * @brief Independent VFS namespace and tracked file lifetime.
 */
#include "cnor/vfs.h"
#include "cnor/fs/path.h"
#include "cnor/text.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_bool_t
cnor_vfs_init(cnor_vfs_t *vfs, cnor_vfs_mount_t **mounts, cnor_size_t capacity)
{
    if (!vfs || !mounts || !capacity || capacity > CNOR_SIZE_MAX / sizeof(*mounts))
    {
        return CNOR_FALSE;
    }
    vfs->mounts = mounts;
    vfs->capacity = capacity;
    vfs->count = 0;
    vfs->files = CNOR_NULL;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_vfs_mount(cnor_vfs_t *vfs, cnor_vfs_mount_t *mount, const char *name, const cnor_fs_t *fs)
{
    if (!vfs || !vfs->mounts || !mount || mount->owner || vfs->count == vfs->capacity ||
        !cnor_fs_path_valid(name) || !fs || !fs->open || !fs->read || !fs->size || !fs->close)
    {
        return CNOR_FALSE;
    }
    for (const char *p = name; *p; ++p)
    {
        if (*p == '/')
        {
            return CNOR_FALSE;
        }
    }
    for (cnor_size_t i = 0; i < vfs->count; ++i)
    {
        if (cnor_text_equal(vfs->mounts[i]->name, name) || vfs->mounts[i] == mount)
        {
            return CNOR_FALSE;
        }
    }
    mount->owner = vfs;
    mount->name = name;
    mount->fs = fs;
    vfs->mounts[vfs->count++] = mount;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_vfs_unmount(cnor_vfs_mount_t *mount)
{
    if (!mount || !mount->owner)
    {
        return CNOR_FALSE;
    }
    cnor_vfs_t *vfs = mount->owner;
    for (const cnor_vfs_file_t *file = vfs->files; file; file = file->next)
    {
        if (file->mount == mount)
        {
            return CNOR_FALSE;
        }
    }
    for (cnor_size_t i = 0; i < vfs->count; ++i)
    {
        if (vfs->mounts[i] == mount)
        {
            --vfs->count;
            for (cnor_size_t j = i; j < vfs->count; ++j)
            {
                vfs->mounts[j] = vfs->mounts[j + 1u];
            }
            vfs->mounts[vfs->count] = CNOR_NULL;
            mount->owner = CNOR_NULL;
            mount->name = CNOR_NULL;
            mount->fs = CNOR_NULL;
            return CNOR_TRUE;
        }
    }
    return CNOR_FALSE;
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
        return CNOR_NULL;
    }
    if (!*path)
    {
        return path;
    }
    return path[0] == '/' ? path + 1 : CNOR_NULL;
}

/**
 * @brief Verify a stable open-file pointer is actually tracked by its owner.
 * @param[in] file Caller-owned open-file storage.
 * @return true for an actual live file, false for copied or closed storage.
 */
static cnor_bool_t
tracked(const cnor_vfs_file_t *file)
{
    if (!file || !file->mount || !file->mount->owner)
    {
        return CNOR_FALSE;
    }
    for (const cnor_vfs_file_t *entry = file->mount->owner->files; entry; entry = entry->next)
    {
        if (entry == file)
        {
            return CNOR_TRUE;
        }
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_vfs_open(cnor_vfs_t *vfs, const char *path, cnor_fs_mode_t mode, cnor_vfs_file_t *file)
{
    if (!vfs || !vfs->mounts || !file || file->mount || !path || *path != '/' ||
        !cnor_fs_path_valid(path + 1) ||
        (mode != CNOR_FS_READ && mode != CNOR_FS_WRITE && mode != CNOR_FS_READ_WRITE))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < vfs->count; ++i)
    {
        cnor_vfs_mount_t *mount = vfs->mounts[i];
        const char *name = relative(mount->name, path + 1);
        if (name)
        {
            cnor_uint32_t cookie = 0;
            if ((mode != CNOR_FS_READ && !mount->fs->write) ||
                !mount->fs->open(mount->fs->context, name, mode, &cookie) || !cookie)
            {
                return CNOR_FALSE;
            }
            file->mount = mount;
            file->cookie = cookie;
            file->position = 0;
            file->mode = mode;
            file->next = vfs->files;
            vfs->files = file;
            return CNOR_TRUE;
        }
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_vfs_close(cnor_vfs_file_t *file)
{
    if (!tracked(file))
    {
        return CNOR_FALSE;
    }
    const cnor_fs_t *fs = file->mount->fs;
    if (!fs->close(fs->context, file->cookie))
    {
        return CNOR_FALSE;
    }
    cnor_vfs_file_t **link = &file->mount->owner->files;
    while (*link != file)
    {
        link = &(*link)->next;
    }
    *link = file->next;
    file->mount = CNOR_NULL;
    file->next = CNOR_NULL;
    file->cookie = 0;
    file->position = 0;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_vfs_read(cnor_vfs_file_t *file, cnor_uint8_t *data, cnor_size_t size, cnor_size_t *actual)
{
    if (!tracked(file) || file->mode == CNOR_FS_WRITE || !actual || (size && !data) ||
        size > CNOR_UINT64_MAX - file->position)
    {
        return CNOR_FALSE;
    }
    cnor_size_t transferred = 0;
    const cnor_fs_t *fs = file->mount->fs;
    if (size && (!fs->read(fs->context, file->cookie, file->position, data, size, &transferred) ||
                 transferred > size))
    {
        return CNOR_FALSE;
    }
    file->position += transferred;
    *actual = transferred;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_vfs_write(cnor_vfs_file_t *file, const cnor_uint8_t *data, cnor_size_t size,
               cnor_size_t *actual)
{
    if (!tracked(file) || file->mode == CNOR_FS_READ || !actual || (size && !data) ||
        size > CNOR_UINT64_MAX - file->position)
    {
        return CNOR_FALSE;
    }
    cnor_size_t transferred = 0;
    const cnor_fs_t *fs = file->mount->fs;
    if (!fs->write ||
        (size && (!fs->write(fs->context, file->cookie, file->position, data, size, &transferred) ||
                  transferred > size)))
    {
        return CNOR_FALSE;
    }
    file->position += transferred;
    *actual = transferred;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_vfs_seek(cnor_vfs_file_t *file, cnor_uint64_t offset)
{
    if (!tracked(file))
    {
        return CNOR_FALSE;
    }
    file->position = offset;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_vfs_tell(const cnor_vfs_file_t *file, cnor_uint64_t *offset)
{
    if (!tracked(file) || !offset)
    {
        return CNOR_FALSE;
    }
    *offset = file->position;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_vfs_size(const cnor_vfs_file_t *file, cnor_uint64_t *bytes)
{
    if (!tracked(file) || !bytes)
    {
        return CNOR_FALSE;
    }
    const cnor_fs_t *fs = file->mount->fs;
    cnor_uint64_t current;
    if (!fs->size(fs->context, file->cookie, &current))
    {
        return CNOR_FALSE;
    }
    *bytes = current;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_vfs_stat(cnor_vfs_t *vfs, const char *path, cnor_fs_metadata_t *metadata)
{
    if (!vfs || !vfs->mounts || !metadata || !path || *path != '/' ||
        !cnor_fs_path_valid(path + 1))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < vfs->count; ++i)
    {
        cnor_vfs_mount_t *mount = vfs->mounts[i];
        const char *name = relative(mount->name, path + 1);
        if (name)
        {
            const cnor_fs_t *fs = mount->fs;
            return fs->stat && fs->stat(fs->context, name, metadata);
        }
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_vfs_readdir(cnor_vfs_t *vfs, const char *path, cnor_size_t index, cnor_fs_entry_t *entry)
{
    if (!vfs || !vfs->mounts || !entry || !path || *path != '/' || !cnor_fs_path_valid(path + 1))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < vfs->count; ++i)
    {
        cnor_vfs_mount_t *mount = vfs->mounts[i];
        const char *name = relative(mount->name, path + 1);
        if (name)
        {
            const cnor_fs_t *fs = mount->fs;
            return fs->readdir && fs->readdir(fs->context, name, index, entry);
        }
    }
    return CNOR_FALSE;
}
