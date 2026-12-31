/**
 * @file
 * @brief Supported on-disk FAT variants.
 */
#ifndef CNOR_FS_FAT_KIND_H
#define CNOR_FS_FAT_KIND_H

/**
 * @brief Exact FAT variant required by the caller.
 */
enum cnor_fs_fat_kind
{
    /**
     * @brief FAT16 with a fixed root directory.
     */
    CNOR_FS_FAT_KIND_16,
    /**
     * @brief FAT32 with a cluster-chain root directory.
     */
    CNOR_FS_FAT_KIND_32
};
/**
 * @brief Alias for a supported on-disk variant.
 */
typedef enum cnor_fs_fat_kind cnor_fs_fat_kind_t;

#endif /* CNOR_FS_FAT_KIND_H */
