/**
 * @file
 * @brief One object reported by a directory listing.
 */
#ifndef CNOR_FS_ENTRY_H
#define CNOR_FS_ENTRY_H

#include "cnor/fs/metadata.h"
#include "cnor/types/size.h"

/**
 * @brief Maximum UTF-16 code units in one filesystem name.
 */
#ifndef CNOR_FS_NAME_UNITS
#    define CNOR_FS_NAME_UNITS 255u

#endif /* CNOR_FS_NAME_UNITS */

/**
 * @brief Maximum bytes in one listed name, including its terminator.
 *
 * A name of at most 255 UTF-16 code units needs at most 765 UTF-8 bytes:
 * a supplementary scalar occupies two code units and four UTF-8 bytes, so
 * one code unit never needs more than three bytes.
 */
#ifndef CNOR_FS_NAME_BYTES
#    define CNOR_FS_NAME_BYTES (CNOR_FS_NAME_UNITS * 3u + 1u)

#endif /* CNOR_FS_NAME_BYTES */

/**
 * @brief One directory entry with its name and metadata.
 */
struct cnor_fs_entry
{
    /**
     * @brief Component name without a separator, in UTF-8.
     */
    char name[CNOR_FS_NAME_BYTES];
    /**
     * @brief Byte count of the name, excluding its terminator.
     */
    cnor_size_t length;
    /**
     * @brief Metadata of the listed object.
     */
    cnor_fs_metadata_t metadata;
};
/**
 * @brief Alias for one listed directory entry.
 */
typedef struct cnor_fs_entry cnor_fs_entry_t;

#endif /* CNOR_FS_ENTRY_H */
