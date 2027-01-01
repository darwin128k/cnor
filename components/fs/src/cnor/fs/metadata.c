/**
 * @file
 * @brief Complete metadata for providers that know only the kind and the size.
 */
#include "cnor/fs/metadata.h"
#include "lh/core/date.h"
#include "lh/core/time.h"
#include "lh/core/numeric/fixed/types.h"

void
cnor_fs_metadata_set(cnor_fs_metadata_t *metadata, cnor_fs_kind_t kind, lh_u64_t size)
{
    metadata->kind = kind;
    metadata->size = size;
    metadata->written.date.year = 0;
    metadata->written.date.month = 0;
    metadata->written.date.day = 0;
    metadata->written.time.hour = 0;
    metadata->written.time.minute = 0;
    metadata->written.time.second = 0;
}
