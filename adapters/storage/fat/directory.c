/**
 * @file
 * @brief Directory traversal with shared short and long filename matching.
 */
#include "adapters/storage/fat/directory.h"
#include "adapters/storage/fat/chain.h"
#include "adapters/storage/fat/layout.h"
#include "adapters/storage/fat/lfn.h"

bool
cnor_fat_lookup(const cnor_fat_t *volume, uint32_t directory, const cnor_fat_name_t *name,
                uint8_t *result)
{
    uint32_t clusters = 1u;
    if (directory && !cnor_fat_chain_length(volume, directory, 0, &clusters))
    {
        return false;
    }
    uint32_t entries = directory ? volume->geometry.cluster_bytes / CNOR_FAT_ENTRY_BYTES
                                 : volume->geometry.root_entries;
    bool found = false;
    cnor_fat_lfn_t pending;
    cnor_fat_lfn_reset(&pending);
    for (uint32_t i = 0; i < clusters; ++i)
    {
        uint64_t offset =
            directory ? cnor_fat_cluster_offset(volume, directory) : volume->geometry.root;
        for (uint32_t j = 0; j < entries; ++j)
        {
            uint8_t entry[CNOR_FAT_ENTRY_BYTES];
            if (!cnor_fat_read_bytes(volume, offset + (uint64_t)j * CNOR_FAT_ENTRY_BYTES, entry,
                                     sizeof(entry)))
            {
                return false;
            }
            if (!entry[0])
            {
                return found;
            }
            if (entry[0] == CNOR_FAT_DELETED)
            {
                cnor_fat_lfn_reset(&pending);
                continue;
            }
            uint8_t attr = entry[CNOR_FAT_ATTR_OFFSET];
            if (attr == CNOR_FAT_LFN_ATTR)
            {
                cnor_fat_lfn_add(&pending, entry);
                continue;
            }
            bool matches = !(attr & (CNOR_FAT_ATTR_VOLUME | CNOR_FAT_ATTR_RESERVED)) &&
                           (cnor_fat_short_matches(entry, name) ||
                            cnor_fat_lfn_matches(&pending, entry, name));
            cnor_fat_lfn_reset(&pending);
            if (matches)
            {
                if (found)
                {
                    return false;
                }
                for (size_t k = 0; k < sizeof(entry); ++k)
                {
                    result[k] = entry[k];
                }
                found = true;
            }
        }
        if (i + 1u < clusters && (!cnor_fat_next_cluster(volume, directory, &directory) ||
                                  !cnor_fat_valid_cluster(volume, directory)))
        {
            return false;
        }
    }
    return found;
}
