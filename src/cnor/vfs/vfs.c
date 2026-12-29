/**
 * @file
 * @brief Independent VFS namespace and tracked file lifetime.
 */
#include "cnor/vfs.h"
#include "cnor/fs/path.h"
#include "cnor/text.h"

bool
cnor_vfs_init(cnor_vfs_t *vfs, cnor_vfs_mount_t **mounts, size_t capacity)
{
    if (!vfs || !mounts || !capacity || capacity > SIZE_MAX / sizeof(*mounts))
    {
        return false;
    }
    vfs->mounts = mounts;
    vfs->capacity = capacity;
    vfs->count = 0;
    vfs->files = NULL;
    return true;
}

bool
cnor_vfs_mount(cnor_vfs_t *vfs, cnor_vfs_mount_t *mount, const char *name, const cnor_fs_t *fs)
{
    if (!vfs || !vfs->mounts || !mount || mount->owner || vfs->count == vfs->capacity ||
        !cnor_fs_path_valid(name) || !fs || !fs->open || !fs->read || !fs->size || !fs->close)
    {
        return false;
    }
    for (const char *p = name; *p; ++p)
    {
        if (*p == '/')
        {
            return false;
        }
    }
    for (size_t i = 0; i < vfs->count; ++i)
    {
        if (cnor_text_equal(vfs->mounts[i]->name, name) || vfs->mounts[i] == mount)
        {
            return false;
        }
    }
    mount->owner = vfs;
    mount->name = name;
    mount->fs = fs;
    vfs->mounts[vfs->count++] = mount;
    return true;
}

bool
cnor_vfs_unmount(cnor_vfs_mount_t *mount)
{
    if (!mount || !mount->owner)
    {
        return false;
    }
    cnor_vfs_t *vfs = mount->owner;
    for (const cnor_vfs_file_t *file = vfs->files; file; file = file->next)
    {
        if (file->mount == mount)
        {
            return false;
        }
    }
    for (size_t i = 0; i < vfs->count; ++i)
    {
        if (vfs->mounts[i] == mount)
        {
            --vfs->count;
            for (size_t j = i; j < vfs->count; ++j)
            {
                vfs->mounts[j] = vfs->mounts[j + 1u];
            }
            vfs->mounts[vfs->count] = NULL;
            mount->owner = NULL;
            mount->name = NULL;
            mount->fs = NULL;
            return true;
        }
    }
    return false;
}

/**
 * @brief Compare a mount name to the first component and return the remaining file path.
 * @param[in] name Borrowed nonempty mount name.
 * @param[in] path Canonical path without its leading slash.
 * @return Relative file path on exact first-component match, null otherwise.
 */
static const char *
relative(const char *name, const char *path)
{
    while (*name && *name == *path)
    {
        ++name;
        ++path;
    }
    return !*name && *path == '/' && path[1] ? path + 1 : NULL;
}

/**
 * @brief Verify a stable open-file pointer is actually tracked by its owner.
 * @param[in] file Caller-owned open-file storage.
 * @return true for an actual live file, false for copied or closed storage.
 */
static bool
tracked(const cnor_vfs_file_t *file)
{
    if (!file || !file->mount || !file->mount->owner)
    {
        return false;
    }
    for (const cnor_vfs_file_t *entry = file->mount->owner->files; entry; entry = entry->next)
    {
        if (entry == file)
        {
            return true;
        }
    }
    return false;
}

bool
cnor_vfs_open(cnor_vfs_t *vfs, const char *path, cnor_fs_mode_t mode, cnor_vfs_file_t *file)
{
    if (!vfs || !vfs->mounts || !file || file->mount || !path || *path != '/' ||
        !cnor_fs_path_valid(path + 1) ||
        (mode != CNOR_FS_READ && mode != CNOR_FS_WRITE && mode != CNOR_FS_READ_WRITE))
    {
        return false;
    }
    for (size_t i = 0; i < vfs->count; ++i)
    {
        cnor_vfs_mount_t *mount = vfs->mounts[i];
        const char *name = relative(mount->name, path + 1);
        if (name)
        {
            uint32_t cookie = 0;
            if ((mode != CNOR_FS_READ && !mount->fs->write) ||
                !mount->fs->open(mount->fs->context, name, mode, &cookie) || !cookie)
            {
                return false;
            }
            file->mount = mount;
            file->cookie = cookie;
            file->position = 0;
            file->mode = mode;
            file->next = vfs->files;
            vfs->files = file;
            return true;
        }
    }
    return false;
}

bool
cnor_vfs_close(cnor_vfs_file_t *file)
{
    if (!tracked(file))
    {
        return false;
    }
    const cnor_fs_t *fs = file->mount->fs;
    if (!fs->close(fs->context, file->cookie))
    {
        return false;
    }
    cnor_vfs_file_t **link = &file->mount->owner->files;
    while (*link != file)
    {
        link = &(*link)->next;
    }
    *link = file->next;
    file->mount = NULL;
    file->next = NULL;
    file->cookie = 0;
    file->position = 0;
    return true;
}

bool
cnor_vfs_read(cnor_vfs_file_t *file, uint8_t *data, size_t size, size_t *actual)
{
    if (!tracked(file) || file->mode == CNOR_FS_WRITE || !actual || (size && !data) ||
        size > UINT64_MAX - file->position)
    {
        return false;
    }
    size_t transferred = 0;
    const cnor_fs_t *fs = file->mount->fs;
    if (size && (!fs->read(fs->context, file->cookie, file->position, data, size, &transferred) ||
                 transferred > size))
    {
        return false;
    }
    file->position += transferred;
    *actual = transferred;
    return true;
}

bool
cnor_vfs_write(cnor_vfs_file_t *file, const uint8_t *data, size_t size, size_t *actual)
{
    if (!tracked(file) || file->mode == CNOR_FS_READ || !actual || (size && !data) ||
        size > UINT64_MAX - file->position)
    {
        return false;
    }
    size_t transferred = 0;
    const cnor_fs_t *fs = file->mount->fs;
    if (!fs->write ||
        (size && (!fs->write(fs->context, file->cookie, file->position, data, size, &transferred) ||
                  transferred > size)))
    {
        return false;
    }
    file->position += transferred;
    *actual = transferred;
    return true;
}

bool
cnor_vfs_seek(cnor_vfs_file_t *file, uint64_t offset)
{
    if (!tracked(file))
    {
        return false;
    }
    file->position = offset;
    return true;
}

bool
cnor_vfs_tell(const cnor_vfs_file_t *file, uint64_t *offset)
{
    if (!tracked(file) || !offset)
    {
        return false;
    }
    *offset = file->position;
    return true;
}

bool
cnor_vfs_size(const cnor_vfs_file_t *file, uint64_t *bytes)
{
    if (!tracked(file) || !bytes)
    {
        return false;
    }
    const cnor_fs_t *fs = file->mount->fs;
    uint64_t current;
    if (!fs->size(fs->context, file->cookie, &current))
    {
        return false;
    }
    *bytes = current;
    return true;
}
