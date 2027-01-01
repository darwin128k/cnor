/**
 * @file
 * @brief Name checks and the last step of every new directory record.
 */
#include "cnor/fs/fat/entry.h"
#include "cnor/fs/fat/allocation.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/directory.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/name.h"
#include "cnor/fs/block.h"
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

lh_bool_t
cnor_fs_fat_entry_prepare(const cnor_fs_fat_t *volume, const char *path, cnor_fs_fat_entry_t *entry)
{
    cnor_fs_fat_name_t name;
    lh_u8_t flags;
    const char *last;
    if (!cnor_fs_fat_parent(volume, path, &entry->directory, &name, &last) || !name.short_valid ||
        !case_flags(last, &flags) ||
        !cnor_fs_fat_directory_vacancy(volume, entry->directory, &name, &entry->vacancy))
    {
        return lh_bool_false;
    }
    lh_u8_t *record = entry->record;
    for (lh_usize_t i = 0; i < CNOR_FS_FAT_ENTRY_BYTES; ++i)
    {
        record[i] = i < CNOR_FS_FAT_NAME_BYTES ? name.short_name[i] : 0u;
    }
    record[CNOR_FS_FAT_CASE_OFFSET] = flags;
    lh_bit_pack_le16(CNOR_FS_FAT_DATE_FIRST, record + CNOR_FS_FAT_CREATED_OFFSET);
    lh_bit_pack_le16(CNOR_FS_FAT_DATE_FIRST, record + CNOR_FS_FAT_ACCESSED_OFFSET);
    lh_bit_pack_le16(CNOR_FS_FAT_DATE_FIRST, record + CNOR_FS_FAT_WRITTEN_OFFSET);
    return lh_bool_true;
}

void
cnor_fs_fat_entry_first(lh_u8_t *record, lh_u32_t cluster)
{
    lh_bit_pack_le16((lh_u16_t)(cluster >> (CNOR_FS_FAT_BYTE_SHIFT * sizeof(lh_u16_t))),
                     record + CNOR_FS_FAT_HIGH_OFFSET);
    lh_bit_pack_le16((lh_u16_t)cluster, record + CNOR_FS_FAT_LOW_OFFSET);
}

lh_bool_t
cnor_fs_fat_entry_store(const cnor_fs_fat_t *volume, cnor_fs_fat_entry_t *entry)
{
    if (!entry->vacancy.record && !extend(volume, entry->directory, &entry->vacancy.record))
    {
        return lh_bool_false;
    }
    /* Keep the directory terminated when its former end is taken. */
    return (!entry->vacancy.follower ||
            cnor_fs_fat_zero_bytes(volume, entry->vacancy.follower, CNOR_FS_FAT_ENTRY_BYTES)) &&
           cnor_fs_block_flush(volume->block) &&
           cnor_fs_fat_write_bytes(volume, entry->vacancy.record, entry->record,
                                   CNOR_FS_FAT_ENTRY_BYTES) &&
           cnor_fs_block_flush(volume->block);
}
