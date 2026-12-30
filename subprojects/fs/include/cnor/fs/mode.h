/**
 * @file
 * @brief Native file open access modes.
 */
#ifndef CNOR_FS_MODE_H
#define CNOR_FS_MODE_H

/**
 * @brief Allowed file open access, not creation or truncation flags.
 */
enum cnor_fs_mode
{
    /**
     * @brief Read-only open.
     */
    CNOR_FS_READ = 1,
    /**
     * @brief Write-only open of an existing file.
     */
    CNOR_FS_WRITE,
    /**
     * @brief Read and write access to an existing file.
     */
    CNOR_FS_READ_WRITE
};
/**
 * @brief Alias for valid file access mode.
 */
typedef enum cnor_fs_mode cnor_fs_mode_t;

#endif /* CNOR_FS_MODE_H */
