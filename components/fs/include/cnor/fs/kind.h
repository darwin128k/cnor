/**
 * @file
 * @brief Kind of an object reported by a filesystem.
 */
#ifndef CNOR_FS_KIND_H
#define CNOR_FS_KIND_H

/**
 * @brief Kind of a filesystem object.
 */
enum cnor_fs_kind
{
    /**
     * @brief A regular file with a readable byte stream.
     */
    CNOR_FS_KIND_FILE = 1,
    /**
     * @brief A directory that lists other objects.
     */
    CNOR_FS_KIND_DIRECTORY
};
/**
 * @brief Alias for a valid filesystem object kind.
 */
typedef enum cnor_fs_kind cnor_fs_kind_t;

#endif /* CNOR_FS_KIND_H */
