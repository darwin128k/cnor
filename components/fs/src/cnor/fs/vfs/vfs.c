/**
 * @file
 * @brief Independent VFS namespace and tracked file lifetime.
 */
#include "cnor/fs/vfs.h"
#include "cnor/fs/path.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_bool_t
cnor_fs_vfs_init(cnor_fs_vfs_t *vfs, cnor_fs_vfs_mount_t **mounts, lh_usize_t capacity)
{
    if (!vfs || !mounts || !capacity || capacity > LH_USIZE_T_MAX / sizeof(*mounts))
    {
        return lh_bool_false;
    }
    vfs->mounts = mounts;
    vfs->capacity = capacity;
    vfs->count = 0;
    vfs->files = lh_null;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_vfs_mount(cnor_fs_vfs_t *vfs, cnor_fs_vfs_mount_t *mount, const char *name,
                  const cnor_fs_t *fs)
{
    if (!vfs || !vfs->mounts || !mount || mount->owner || vfs->count == vfs->capacity ||
        !cnor_fs_path_valid(name) || !fs || !fs->open || !fs->read || !fs->size || !fs->close)
    {
        return lh_bool_false;
    }
    for (const char *p = name; *p; ++p)
    {
        if (*p == '/')
        {
            return lh_bool_false;
        }
    }
    for (lh_usize_t i = 0; i < vfs->count; ++i)
    {
        if (lh_str_ptr_equals(vfs->mounts[i]->name, name, lh_bool_false) || vfs->mounts[i] == mount)
        {
            return lh_bool_false;
        }
    }
    mount->owner = vfs;
    mount->name = name;
    mount->fs = fs;
    vfs->mounts[vfs->count++] = mount;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_vfs_unmount(cnor_fs_vfs_mount_t *mount)
{
    if (!mount || !mount->owner)
    {
        return lh_bool_false;
    }
    cnor_fs_vfs_t *vfs = mount->owner;
    for (const cnor_fs_vfs_file_t *file = vfs->files; file; file = file->next)
    {
        if (file->mount == mount)
        {
            return lh_bool_false;
        }
    }
    for (lh_usize_t i = 0; i < vfs->count; ++i)
    {
        if (vfs->mounts[i] == mount)
        {
            --vfs->count;
            for (lh_usize_t j = i; j < vfs->count; ++j)
            {
                vfs->mounts[j] = vfs->mounts[j + 1u];
            }
            vfs->mounts[vfs->count] = lh_null;
            mount->owner = lh_null;
            mount->name = lh_null;
            mount->fs = lh_null;
            return lh_bool_true;
        }
    }
    return lh_bool_false;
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
        return lh_null;
    }
    if (!*path)
    {
        return path;
    }
    return path[0] == '/' ? path + 1 : lh_null;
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
        return lh_bool_false;
    }
    for (const cnor_fs_vfs_file_t *entry = file->mount->owner->files; entry; entry = entry->next)
    {
        if (entry == file)
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

lh_bool_t
cnor_fs_vfs_open(cnor_fs_vfs_t *vfs, const char *path, cnor_fs_mode_t mode,
                 cnor_fs_vfs_file_t *file)
{
    if (!vfs || !vfs->mounts || !file || file->mount || !path || *path != '/' ||
        !cnor_fs_path_valid(path + 1) ||
        (mode != CNOR_FS_READ && mode != CNOR_FS_WRITE && mode != CNOR_FS_READ_WRITE))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < vfs->count; ++i)
    {
        cnor_fs_vfs_mount_t *mount = vfs->mounts[i];
        const char *name = relative(mount->name, path + 1);
        if (name)
        {
            lh_u32_t cookie = 0;
            if ((mode != CNOR_FS_READ && !mount->fs->write) ||
                !mount->fs->open(mount->fs->context, name, mode, &cookie) || !cookie)
            {
                return lh_bool_false;
            }
            file->mount = mount;
            file->cookie = cookie;
            file->position = 0;
            file->mode = mode;
            file->next = vfs->files;
            vfs->files = file;
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

lh_bool_t
cnor_fs_vfs_close(cnor_fs_vfs_file_t *file)
{
    if (!tracked(file))
    {
        return lh_bool_false;
    }
    const cnor_fs_t *fs = file->mount->fs;
    if (!fs->close(fs->context, file->cookie))
    {
        return lh_bool_false;
    }
    cnor_fs_vfs_file_t **link = &file->mount->owner->files;
    while (*link != file)
    {
        link = &(*link)->next;
    }
    *link = file->next;
    file->mount = lh_null;
    file->next = lh_null;
    file->cookie = 0;
    file->position = 0;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_vfs_read(cnor_fs_vfs_file_t *file, lh_u8_t *data, lh_usize_t size, lh_usize_t *actual)
{
    if (!tracked(file) || file->mode == CNOR_FS_WRITE || !actual || (size && !data) ||
        size > LH_U64_T_MAX - file->position)
    {
        return lh_bool_false;
    }
    lh_usize_t transferred = 0;
    const cnor_fs_t *fs = file->mount->fs;
    if (size && (!fs->read(fs->context, file->cookie, file->position, data, size, &transferred) ||
                 transferred > size))
    {
        return lh_bool_false;
    }
    file->position += transferred;
    *actual = transferred;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_vfs_write(cnor_fs_vfs_file_t *file, const lh_u8_t *data, lh_usize_t size,
                  lh_usize_t *actual)
{
    if (!tracked(file) || file->mode == CNOR_FS_READ || !actual || (size && !data) ||
        size > LH_U64_T_MAX - file->position)
    {
        return lh_bool_false;
    }
    lh_usize_t transferred = 0;
    const cnor_fs_t *fs = file->mount->fs;
    if (!fs->write ||
        (size && (!fs->write(fs->context, file->cookie, file->position, data, size, &transferred) ||
                  transferred > size)))
    {
        return lh_bool_false;
    }
    file->position += transferred;
    *actual = transferred;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_vfs_seek(cnor_fs_vfs_file_t *file, lh_u64_t offset)
{
    if (!tracked(file))
    {
        return lh_bool_false;
    }
    file->position = offset;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_vfs_tell(const cnor_fs_vfs_file_t *file, lh_u64_t *offset)
{
    if (!tracked(file) || !offset)
    {
        return lh_bool_false;
    }
    *offset = file->position;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_vfs_size(const cnor_fs_vfs_file_t *file, lh_u64_t *bytes)
{
    if (!tracked(file) || !bytes)
    {
        return lh_bool_false;
    }
    const cnor_fs_t *fs = file->mount->fs;
    lh_u64_t current;
    if (!fs->size(fs->context, file->cookie, &current))
    {
        return lh_bool_false;
    }
    *bytes = current;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_vfs_stat(cnor_fs_vfs_t *vfs, const char *path, cnor_fs_metadata_t *metadata)
{
    if (!vfs || !vfs->mounts || !metadata || !path || *path != '/' || !cnor_fs_path_valid(path + 1))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < vfs->count; ++i)
    {
        cnor_fs_vfs_mount_t *mount = vfs->mounts[i];
        const char *name = relative(mount->name, path + 1);
        if (name)
        {
            const cnor_fs_t *fs = mount->fs;
            return fs->stat && fs->stat(fs->context, name, metadata);
        }
    }
    return lh_bool_false;
}

lh_bool_t
cnor_fs_vfs_readdir(cnor_fs_vfs_t *vfs, const char *path, lh_usize_t index, cnor_fs_entry_t *entry)
{
    if (!vfs || !vfs->mounts || !entry || !path || *path != '/' || !cnor_fs_path_valid(path + 1))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < vfs->count; ++i)
    {
        cnor_fs_vfs_mount_t *mount = vfs->mounts[i];
        const char *name = relative(mount->name, path + 1);
        if (name)
        {
            const cnor_fs_t *fs = mount->fs;
            return fs->readdir && fs->readdir(fs->context, name, index, entry);
        }
    }
    return lh_bool_false;
}

/**
 * @brief Find the provider of an entry below a mount.
 * @param[in] vfs Untrusted namespace.
 * @param[in] path Untrusted absolute path.
 * @param[out] name Path of the entry relative to its mount.
 * @return Provider, or NULL for an invalid path, a missing mount or the mount itself.
 */
static const cnor_fs_t *
provider(const cnor_fs_vfs_t *vfs, const char *path, const char **name)
{
    if (!vfs || !vfs->mounts || !path || *path != '/' || !cnor_fs_path_valid(path + 1))
    {
        return lh_null;
    }
    for (lh_usize_t i = 0; i < vfs->count; ++i)
    {
        *name = relative(vfs->mounts[i]->name, path + 1);
        if (*name)
        {
            return **name ? vfs->mounts[i]->fs : lh_null;
        }
    }
    return lh_null;
}

lh_bool_t
cnor_fs_vfs_create(cnor_fs_vfs_t *vfs, const char *path)
{
    const char *name;
    const cnor_fs_t *fs = provider(vfs, path, &name);
    return fs && fs->create && fs->create(fs->context, name);
}

lh_bool_t
cnor_fs_vfs_remove(cnor_fs_vfs_t *vfs, const char *path)
{
    const char *name;
    const cnor_fs_t *fs = provider(vfs, path, &name);
    return fs && fs->remove && fs->remove(fs->context, name);
}

lh_bool_t
cnor_fs_vfs_mkdir(cnor_fs_vfs_t *vfs, const char *path)
{
    const char *name;
    const cnor_fs_t *fs = provider(vfs, path, &name);
    return fs && fs->mkdir && fs->mkdir(fs->context, name);
}

lh_bool_t
cnor_fs_vfs_rename(cnor_fs_vfs_t *vfs, const char *from, const char *to)
{
    const char *old_name;
    const char *new_name;
    const cnor_fs_t *fs = provider(vfs, from, &old_name);
    return fs && fs == provider(vfs, to, &new_name) && fs->rename &&
           fs->rename(fs->context, old_name, new_name);
}

lh_bool_t
cnor_fs_vfs_resize(cnor_fs_vfs_file_t *file, lh_u64_t size)
{
    if (!tracked(file) || file->mode == CNOR_FS_READ)
    {
        return lh_bool_false;
    }
    const cnor_fs_t *fs = file->mount->fs;
    return fs->resize && fs->resize(fs->context, file->cookie, size);
}
