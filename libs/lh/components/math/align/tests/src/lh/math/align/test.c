/**
 * @file lh/math/align/test.c
 * @brief Verify alignment relations around boundaries at every power of two.
 */
#include "lh/math/align.h"
#include "lh/numeric/fixed/limits.h"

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
    return lh_math_align_offset_u64(0x12345u, 0x1000u) != 0x345u ||
           lh_math_align_down_u64(0x12345u, 0x1000u) != 0x12000u ||
           lh_math_align_is_u64(0x12345u, 0x1000u) || !lh_math_align_is_u64(0x12000u, 0x1000u);
}
