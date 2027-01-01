/**
 * @file
 * @brief Name checks and the last step of every new directory record.
 */
#include "cnor/fs/fat/entry.h"
#include "cnor/fs/fat/alias.h"
#include "cnor/fs/fat/allocation.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/directory.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/lfn.h"
#include "cnor/fs/fat/lfn/encode.h"
#include "cnor/fs/fat/name.h"
#include "cnor/fs/block.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Alias numbers examined during one pass over a directory, one per bit.
 */
#ifndef CNOR_FS_FAT_ENTRY_WINDOW
#    define CNOR_FS_FAT_ENTRY_WINDOW 32u
#endif /* CNOR_FS_FAT_ENTRY_WINDOW */
/**
 * @brief Mark of a deleted record.
 */
static const lh_u8_t deleted = CNOR_FS_FAT_DELETED;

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
 * @brief Make room for more records in a cluster-based directory.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster of the directory, zero for the fixed FAT16 root.
 * @param[in] records Nonzero number of missing records.
 * @return true if the directory could grow.
 */
static lh_bool_t
extend(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_u32_t records)
{
    lh_u32_t clusters;
    lh_u32_t last;
    lh_u32_t added;
    lh_u32_t count = (records * CNOR_FS_FAT_ENTRY_BYTES + volume->geometry.cluster_bytes - 1u) >>
                     volume->geometry.cluster_shift;
    return directory && cnor_fs_fat_chain_length(volume, directory, 0u, &clusters) &&
           clusters + count <= CNOR_FS_FAT_DIRECTORY_BYTES_MAX >> volume->geometry.cluster_shift &&
           cnor_fs_fat_chain_seek(volume, directory,
                                  (clusters - 1u) << volume->geometry.cluster_shift, &last) &&
           cnor_fs_fat_allocation_append(volume, last, count, &added);
}

/**
 * @brief Collect the alias numbers of a name that a directory already uses.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] basis Reduced name.
 * @param[in] first Number that belongs to the lowest bit.
 * @param[out] used One bit for each number of the window.
 * @return true if the whole directory was read.
 */
static lh_bool_t
collect(const cnor_fs_fat_t *volume, lh_u32_t directory, const lh_u8_t *basis, lh_u32_t first,
        lh_u32_t *used)
{
    lh_u32_t cluster = directory;
    lh_u32_t clusters = 1u;
    lh_u32_t records = directory ? volume->geometry.cluster_bytes / CNOR_FS_FAT_ENTRY_BYTES
                                 : volume->geometry.root_entries;
    if (directory && !cnor_fs_fat_chain_length(volume, directory, 0u, &clusters))
    {
        return lh_bool_false;
    }
    *used = 0;
    while (clusters--)
    {
        lh_u64_t offset =
            directory ? cnor_fs_fat_cluster_offset(volume, cluster) : volume->geometry.root;
        for (lh_u32_t i = 0; i < records; ++i)
        {
            lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
            if (!cnor_fs_fat_read_bytes(volume, offset + (lh_u64_t)i * sizeof(record), record,
                                        sizeof(record)))
            {
                return lh_bool_false;
            }
            if (!record[0])
            {
                return lh_bool_true;
            }
            lh_u32_t number = record[CNOR_FS_FAT_ATTR_OFFSET] == CNOR_FS_FAT_LFN_ATTR
                                  ? 0u
                                  : cnor_fs_fat_alias_recognize(basis, record);
            if (number >= first && number - first < CNOR_FS_FAT_ENTRY_WINDOW)
            {
                *used |= 1u << (number - first);
            }
        }
        if (clusters && !cnor_fs_fat_next_cluster(volume, cluster, &cluster))
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

/**
 * @brief Choose the lowest free alias of a long name.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] name Validated name that no alias can represent.
 * @param[out] alias Eleven bytes of the short name.
 * @return true if a number is free and the directory is readable.
 */
static lh_bool_t
choose(const cnor_fs_fat_t *volume, lh_u32_t directory, const cnor_fs_fat_name_t *name,
       lh_u8_t *alias)
{
    lh_u8_t basis[CNOR_FS_FAT_NAME_BYTES];
    lh_u32_t used;
    cnor_fs_fat_alias_derive(name, basis);
    for (lh_u32_t first = 1u; first <= CNOR_FS_FAT_ALIAS_MAX - CNOR_FS_FAT_ENTRY_WINDOW;
         first += CNOR_FS_FAT_ENTRY_WINDOW)
    {
        if (!collect(volume, directory, basis, first, &used))
        {
            return lh_bool_false;
        }
        for (lh_u32_t i = 0; i < CNOR_FS_FAT_ENTRY_WINDOW; ++i)
        {
            if (!(used & 1u << i))
            {
                cnor_fs_fat_alias_number(basis, first + i, alias);
                return lh_bool_true;
            }
        }
    }
    return lh_bool_false;
}

lh_bool_t
cnor_fs_fat_entry_prepare(const cnor_fs_fat_t *volume, const char *path, cnor_fs_fat_entry_t *entry)
{
    cnor_fs_fat_name_t name;
    lh_u8_t flags;
    lh_u32_t records = 1u;
    lh_u8_t *record = entry->record;
    if (!cnor_fs_fat_parent(volume, path, &entry->directory, &name, &entry->component))
    {
        return lh_bool_false;
    }
    if (!case_flags(entry->component, &flags) || !name.short_valid)
    {
        flags = 0;
        records += (lh_u32_t)(name.count + CNOR_FS_FAT_LFN_UNITS - 1u) / CNOR_FS_FAT_LFN_UNITS;
    }
    if (!cnor_fs_fat_directory_vacancy(volume, entry->directory, &name, records, &entry->vacancy))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < CNOR_FS_FAT_ENTRY_BYTES; ++i)
    {
        record[i] = i < CNOR_FS_FAT_NAME_BYTES ? name.short_name[i] : 0u;
    }
    /* The name itself is unused, so only a name without a short form needs another one. */
    if (!name.short_valid && !choose(volume, entry->directory, &name, record))
    {
        return lh_bool_false;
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

/**
 * @brief Delete consecutive records, the last one first.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] first First record to delete.
 * @param[in] after First record to keep.
 * @return true after all writes.
 */
static lh_bool_t
clear(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_u32_t first, lh_u32_t after)
{
    while (after > first)
    {
        lh_u64_t address;
        if (!cnor_fs_fat_directory_address(volume, directory, --after, &address) ||
            !cnor_fs_fat_write_bytes(volume, address, &deleted, sizeof(deleted)))
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

/**
 * @brief Make every record of the run safe to read before the directory reaches it.
 * @param[in] volume Live volume.
 * @param[in] entry Prepared record.
 * @return true once only the former end record still ends the directory.
 */
static lh_bool_t
open_run(const cnor_fs_fat_t *volume, const cnor_fs_fat_entry_t *entry)
{
    const cnor_fs_fat_vacancy_t *vacancy = &entry->vacancy;
    lh_u32_t after = vacancy->first + vacancy->records;
    lh_u64_t address;
    if (vacancy->missing && !extend(volume, entry->directory, vacancy->missing))
    {
        return lh_bool_false;
    }
    if (vacancy->follower &&
        (!cnor_fs_fat_directory_address(volume, entry->directory, after, &address) ||
         !cnor_fs_fat_zero_bytes(volume, address, CNOR_FS_FAT_ENTRY_BYTES)))
    {
        return lh_bool_false;
    }
    return clear(volume, entry->directory, vacancy->end + 1u, after) &&
           cnor_fs_block_flush(volume->block);
}

lh_bool_t
cnor_fs_fat_entry_store(const cnor_fs_fat_t *volume, cnor_fs_fat_entry_t *entry)
{
    lh_u32_t position = entry->vacancy.first;
    lh_u32_t remaining = entry->vacancy.records;
    lh_u8_t checksum = cnor_fs_fat_lfn_checksum(entry->record);
    if (!open_run(volume, entry))
    {
        return lh_bool_false;
    }
    while (remaining--)
    {
        lh_u8_t part[CNOR_FS_FAT_ENTRY_BYTES];
        /* The long name is complete on the medium before its record makes it valid. */
        lh_bool_t ok =
            remaining ? cnor_fs_fat_lfn_encode(entry->component, (lh_u8_t)remaining, checksum, part)
                      : cnor_fs_block_flush(volume->block);
        if (!ok ||
            !cnor_fs_fat_directory_address(volume, entry->directory, position, &entry->address) ||
            !cnor_fs_fat_write_bytes(volume, entry->address, remaining ? part : entry->record,
                                     sizeof(part)) ||
            (!remaining && !cnor_fs_block_flush(volume->block)))
        {
            (void)clear(volume, entry->directory, entry->vacancy.first, position + 1u);
            (void)cnor_fs_block_flush(volume->block);
            return lh_bool_false;
        }
        ++position;
    }
    return lh_bool_true;
}
