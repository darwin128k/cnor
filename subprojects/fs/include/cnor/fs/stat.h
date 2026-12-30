/**
 * @file
 * @brief Native filesystem metadata query callback.
 */
#ifndef CNOR_FS_STAT_H
#define CNOR_FS_STAT_H

#include "cnor/fs/metadata.h"
#include "cnor/types/boolean.h"

/**
 * @brief Read metadata of one path without opening it.
 * @param[in,out] context Serialized live filesystem state.
 * @param[in] path Canonical relative path; an empty path names the volume root.
 * @param[out] metadata Writable metadata, unchanged on failure.
 * @return true when the path exists and its metadata was reported.
 */
typedef cnor_bool_t (*cnor_fs_stat_fn_t)(void *context, const char *path,
                                         cnor_fs_metadata_t *metadata);

#endif /* CNOR_FS_STAT_H */
