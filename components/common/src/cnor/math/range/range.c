/**
 * @file
 * @brief Compare an interval with its extent without forming an endpoint.
 */
#include "cnor/math/range.h"

lh_bool_t
cnor_math_range_size(lh_usize_t extent, lh_usize_t offset, lh_usize_t size)
{
    return offset <= extent && size <= extent - offset;
}

lh_bool_t
cnor_math_range_u64(lh_u64_t extent, lh_u64_t offset, lh_u64_t size)
{
    return offset <= extent && size <= extent - offset;
}
