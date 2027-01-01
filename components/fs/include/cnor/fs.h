/**
 * @file
 * @brief Native filesystem provider without block-device or mount-table dependency.
 */
#ifndef CNOR_FS_H
#define CNOR_FS_H

#include "cnor/fs/open.h"
#include "cnor/fs/read.h"
#include "cnor/fs/write.h"
#include "cnor/fs/size.h"
#include "cnor/fs/create.h"
#include "cnor/fs/resize.h"
#include "cnor/fs/remove.h"
#include "cnor/fs/mkdir.h"
#include "cnor/fs/rename.h"
#include "cnor/fs/close.h"
#include "cnor/fs/stat.h"
#include "cnor/fs/readdir.h"

/**
 * @brief Native filesystem operations on regular files.
 * A filesystem may be memory-backed, block-backed or remote.
 */
struct cnor_fs
{
    /**
     * @brief Required open callback.
     */
    cnor_fs_open_fn_t open;
    /**
     * @brief Required read callback.
     */
    cnor_fs_read_fn_t read;
    /**
     * @brief Optional write callback; null means read-only.
     */
    cnor_fs_write_fn_t write;
    /**
     * @brief Required current file size query.
     */
    cnor_fs_size_fn_t size;
    /**
     * @brief Required retry-safe close callback.
     */
    cnor_fs_close_fn_t close;
    /**
     * @brief Optional metadata query; null means no metadata is available.
     */
    cnor_fs_stat_fn_t stat;
    /**
     * @brief Optional directory listing; null means no listing is available.
     */
    cnor_fs_readdir_fn_t readdir;
    /**
     * @brief Optional file creation; null means the set of files is fixed.
     */
    cnor_fs_create_fn_t create;
    /**
     * @brief Optional length change; null means every file keeps its length.
     */
    cnor_fs_resize_fn_t resize;
    /**
     * @brief Optional removal of files and empty directories; null means nothing goes away.
     */
    cnor_fs_remove_fn_t remove;
    /**
     * @brief Optional directory creation; null means the set of directories is fixed.
     */
    cnor_fs_mkdir_fn_t mkdir;
    /**
     * @brief Optional renaming and moving; null means every entry keeps its name.
     */
    cnor_fs_rename_fn_t rename;
    /**
     * @brief Borrowed provider state.
     */
    void *context;
};
/**
 * @brief Alias for a native filesystem descriptor.
 */
typedef struct cnor_fs cnor_fs_t;

#endif /* CNOR_FS_H */
