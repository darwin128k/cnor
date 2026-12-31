/**
 * @file
 * @brief Store the directory record of a new empty file.
 */
#include "cnor/fs/fat/create.h"
#include "cnor/fs/fat/allocation.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/directory.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/name.h"
#include "cnor/fs/block.h"
#include "cnor/fs/path.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Express the case of a short name in the flags of its record.
 * @param[in] component Name as given, up to a slash or the end.
 * @param[out] flags Case flags.
 * @return true if neither the base nor the extension mixes cases.
 */
static lh_bool_t
case_flags(const char *component, lh_u8_t *flags)
{
    lh_u8_t lower = 0;
    lh_u8_t upper = 0;
    lh_u8_t part = CNOR_FS_FAT_CASE_BASE;
    for (; *component && *component != '/'; ++component)
    {
        if (*component == '.')
        {
            part = CNOR_FS_FAT_CASE_EXT;
        }
        else if (*component >= 'a' && *component <= 'z')
        {
            lower |= part;
        }
        else if (*component >= 'A' && *component <= 'Z')
        {
            upper |= part;
        }
    }
    *flags = lower;
    return !(lower & upper);
}

/**
 * @brief Make room for one record in a full cluster-based directory.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster of the directory.
 * @param[out] record Offset of the first record in the added cluster.
 * @return true if the directory could grow.
 */
static lh_bool_t
extend(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_u64_t *record)
{
    lh_u32_t clusters;
    lh_u32_t last;
    lh_u32_t added;
    if (!directory || !cnor_fs_fat_chain_length(volume, directory, 0u, &clusters) ||
        clusters >= CNOR_FS_FAT_DIRECTORY_BYTES_MAX >> volume->geometry.cluster_shift ||
        !cnor_fs_fat_chain_seek(volume, directory,
                                (clusters - 1u) << volume->geometry.cluster_shift, &last) ||
        !cnor_fs_fat_allocation_append(volume, last, 1u, &added))
    {
        return lh_bool_false;
    }
    *record = cnor_fs_fat_cluster_offset(volume, added);
    return lh_bool_true;
}

/**
 * @brief Create one empty file.
 * @param[in,out] context Live serialized writable volume.
 * @param[in] path Canonical relative path that does not exist yet.
 * @return true once the record is stored.
 */
static lh_bool_t
create_file(void *context, const char *path)
{
    cnor_fs_fat_t *volume = context;
    cnor_fs_fat_name_t name;
    cnor_fs_fat_vacancy_t vacancy;
    lh_u32_t directory;
    lh_u8_t flags;
    const char *last;
    if (!volume || !cnor_fs_path_valid(path) ||
        !cnor_fs_fat_parent(volume, path, &directory, &name, &last) || !name.short_valid ||
        !case_flags(last, &flags) ||
        !cnor_fs_fat_directory_vacancy(volume, directory, &name, &vacancy) ||
        (!vacancy.record && !extend(volume, directory, &vacancy.record)))
    {
        return lh_bool_false;
    }
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    for (lh_usize_t i = 0; i < sizeof(record); ++i)
    {
        record[i] = i < CNOR_FS_FAT_NAME_BYTES ? name.short_name[i] : 0u;
    }
    record[CNOR_FS_FAT_ATTR_OFFSET] = CNOR_FS_FAT_ATTR_ARCHIVE;
    record[CNOR_FS_FAT_CASE_OFFSET] = flags;
    lh_bit_pack_le16(CNOR_FS_FAT_DATE_FIRST, record + CNOR_FS_FAT_CREATED_OFFSET);
    lh_bit_pack_le16(CNOR_FS_FAT_DATE_FIRST, record + CNOR_FS_FAT_ACCESSED_OFFSET);
    lh_bit_pack_le16(CNOR_FS_FAT_DATE_FIRST, record + CNOR_FS_FAT_WRITTEN_OFFSET);
    /* Keep the directory terminated when its former end is taken. */
    return (!vacancy.follower ||
            (cnor_fs_fat_zero_bytes(volume, vacancy.follower, CNOR_FS_FAT_ENTRY_BYTES) &&
             cnor_fs_block_flush(volume->block))) &&
           cnor_fs_fat_write_bytes(volume, vacancy.record, record, sizeof(record)) &&
           cnor_fs_block_flush(volume->block);
}

lh_bool_t
cnor_fs_fat_create_enable(cnor_fs_fat_t *volume)
{
    if (!volume || !volume->fs.write)
    {
        return lh_bool_false;
    }
    volume->fs.create = create_file;
    return lh_bool_true;
}
