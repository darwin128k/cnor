/**
 * @file lh/math/range/range.c
 * @brief Compare an interval with its extent without forming an endpoint.
 */
#include "lh/math/range.h"

lh_bool_t
lh_math_range_size(lh_size_t extent, lh_size_t offset, lh_size_t size)
{
    return offset <= extent && size <= extent - offset;
}

lh_bool_t
lh_math_range_u64(lh_uint64_t extent, lh_uint64_t offset, lh_uint64_t size)
{
    return offset <= extent && size <= extent - offset;
}
