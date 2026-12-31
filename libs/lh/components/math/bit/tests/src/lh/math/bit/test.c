/**
 * @file lh/math/bit/test.c
 * @brief Test constant expressions, operator precedence and single evaluation.
 */
#include "lh/math/bit.h"

/**
 * @typedef char lh_math_bit_check_t[(LH_MATH_BIT_AND(0xabu, 0x3cu) == 0x28u) ? 1 : -1]
 * @brief Conjunction works in an integer constant expression.
 */
typedef char lh_math_bit_check_t[(LH_MATH_BIT_AND(0xabu, 0x3cu) == 0x28u) ? 1 : -1];

/**
 * @brief Exercise all six native integer operations.
 * @return Zero for success.
 */
int
main(void)
{
    unsigned long left = 0xabu;
    unsigned long right = 0x3cu;
    unsigned int count = 2u;

    if (LH_MATH_BIT_AND(left++, right++) != 0x28u || left != 0xacu || right != 0x3du)
    {
        return 1;
    }
    if (LH_MATH_BIT_OR(0xabu, 0x3cu) != 0xbfu || LH_MATH_BIT_XOR(0xabu, 0x3cu) != 0x97u ||
        LH_MATH_BIT_NOT(0ul) != (unsigned long)-1)
    {
        return 2;
    }
    if (LH_MATH_BIT_SHL(1ul + 2ul, count++) != 12ul || count != 3u ||
        LH_MATH_BIT_SHR(0xf0ul, count++) != 0x1eul || count != 4u)
    {
        return 3;
    }
    if (LH_MATH_BIT_OR(1u, 2u) * 2u != 6u || LH_MATH_BIT_SHL(1ull, 63u) != 0x8000000000000000ull)
    {
        return 4;
    }
    return 0;
}
