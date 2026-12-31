/**
 * @file
 * @brief Validate byte subranges before forming pointers.
 */
#include "lh/null.h"
#include "lh/memory/view.h"
#include "lh/math/range.h"

const lh_uint8_t *
lh_memory_view_read(const void *data, lh_size_t extent, lh_size_t offset, lh_size_t size)
{
    return data && lh_math_range_size(extent, offset, size) ? (const lh_uint8_t *)data + offset
                                                            : LH_NULL;
}

lh_uint8_t *
lh_memory_view_write(void *data, lh_size_t extent, lh_size_t offset, lh_size_t size)
{
    return data && lh_math_range_size(extent, offset, size) ? (lh_uint8_t *)data + offset : LH_NULL;
}
