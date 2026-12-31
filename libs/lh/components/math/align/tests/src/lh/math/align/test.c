/**
 * @file lh/math/align/test.c
 * @brief Verify alignment relations around boundaries at every power of two.
 */
#include "lh/math/align.h"
#include "lh/null.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/limits.h"

/**
 * @brief Compare all three relations with an independent remainder.
 * @param[in] value Value to inspect.
 * @param[in] alignment Nonzero power of two.
 * @return Zero for success.
 */
static int
lh_math_align_verify(lh_uint64_t value, lh_uint64_t alignment)
{
    lh_uint64_t remainder = value % alignment;
    return lh_math_align_offset_u64(value, alignment) != remainder ||
           lh_math_align_down_u64(value, alignment) != value - remainder ||
           !lh_math_align_is_u64(value, alignment) != (remainder != 0u);
}

/**
 * @brief Check upward rounding, rejected alignments and unchanged output.
 * @return Zero for success.
 */
static int
lh_math_align_verify_up_u64(void)
{
    lh_uint64_t out = 0u;
    if (!(lh_math_align_up_u64(5, 4, &out) && out == 8))
    {
        return 1;
    }
    if (!(lh_math_align_up_u64(8, 4, &out) && out == 8))
    {
        return 1;
    }
    if (!(lh_math_align_up_u64(0, 4, &out) && out == 0))
    {
        return 1;
    }
    if (!(lh_math_align_up_u64(LH_UINT64_MAX, 1, &out) && out == LH_UINT64_MAX))
    {
        return 1;
    }
    if (!(lh_math_align_up_u64(LH_UINT64_MAX - 1, 2, &out) && out == LH_UINT64_MAX - 1))
    {
        return 1;
    }
    if (!(!lh_math_align_up_u64(LH_UINT64_MAX, 2, &out) && out == LH_UINT64_MAX - 1))
    {
        return 1;
    }
    if (!(!lh_math_align_up_u64(LH_UINT64_MAX, 4, &out) && out == LH_UINT64_MAX - 1))
    {
        return 1;
    }
    if (!(!lh_math_align_up_u64(5, 0, &out) && out == LH_UINT64_MAX - 1))
    {
        return 1;
    }
    if (!(!lh_math_align_up_u64(5, 3, &out) && out == LH_UINT64_MAX - 1))
    {
        return 1;
    }
    if (!(!lh_math_align_up_u64(0, 1, LH_NULL)))
    {
        return 1;
    }
    return 0;
}

/**
 * @brief Check upward rounding, rejected alignments and unchanged output.
 * @return Zero for success.
 */
static int
lh_math_align_verify_up_size(void)
{
    lh_size_t out = 0u;
    if (!(lh_math_align_up_size(5, 4, &out) && out == 8))
    {
        return 1;
    }
    if (!(lh_math_align_up_size(8, 4, &out) && out == 8))
    {
        return 1;
    }
    if (!(!lh_math_align_up_size(LH_SIZE_MAX, 2, &out) && out == 8))
    {
        return 1;
    }
    if (!(!lh_math_align_up_size(5, 0, &out) && out == 8))
    {
        return 1;
    }
    if (!(!lh_math_align_up_size(5, 3, &out) && out == 8))
    {
        return 1;
    }
    if (!(lh_math_align_up_size(LH_SIZE_MAX, 1, &out) && out == LH_SIZE_MAX))
    {
        return 1;
    }
    if (!(lh_math_align_up_size(LH_SIZE_MAX - 1, 2, &out) && out == LH_SIZE_MAX - 1))
    {
        return 1;
    }
    if (!(!lh_math_align_up_size(0, 1, LH_NULL)))
    {
        return 1;
    }
    if (!(lh_math_align_up_size(0, 4, &out) && out == 0))
    {
        return 1;
    }
    return 0;
}

/**
 * @brief Check boundaries, their neighbors and extremes for every alignment.
 * @return Zero for success.
 */
int
main(void)
{
    lh_uint64_t alignment = 1u;
    for (;;)
    {
        lh_uint64_t last = LH_UINT64_MAX - (alignment - 1u);
        if (lh_math_align_verify(0u, alignment) || lh_math_align_verify(1u, alignment) ||
            lh_math_align_verify(alignment - 1u, alignment) ||
            lh_math_align_verify(alignment, alignment) ||
            lh_math_align_verify(alignment + 1u, alignment) ||
            lh_math_align_verify(last - 1u, alignment) || lh_math_align_verify(last, alignment) ||
            lh_math_align_verify(LH_UINT64_MAX, alignment))
        {
            return 1;
        }
        if (alignment > LH_UINT64_MAX / 2u)
        {
            break;
        }
        alignment *= 2u;
    }
    /* Literal results do not depend on the remainder used above. */
    return lh_math_align_verify_up_u64() || lh_math_align_verify_up_size() ||
           lh_math_align_offset_u64(0x12345u, 0x1000u) != 0x345u ||
           lh_math_align_down_u64(0x12345u, 0x1000u) != 0x12000u ||
           lh_math_align_is_u64(0x12345u, 0x1000u) || !lh_math_align_is_u64(0x12000u, 0x1000u);
}
