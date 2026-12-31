/**
 * @file
 * @brief Native filesystem directory listing callback.
 */
#ifndef CNOR_FS_READDIR_H
#define CNOR_FS_READDIR_H

#include "cnor/fs/entry.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Read one entry of a directory by its position.
 * @param[in,out] context Serialized live filesystem state.
 * @param[in] path Canonical relative path of a directory; empty names the volume root.
 * @param[in] index Zero-based position of the entry within the directory.
 * @param[out] entry Writable entry, unchanged on failure.
 * @return true when the entry exists and was reported.
 *
 * A position beyond the last entry is not an error of the medium: the
 * callback returns false and the caller stops the listing.
 */
typedef cnor_bool_t (*cnor_fs_readdir_fn_t)(void *context, const char *path, cnor_size_t index,
                                            cnor_fs_entry_t *entry);

#endif /* CNOR_FS_READDIR_H */
