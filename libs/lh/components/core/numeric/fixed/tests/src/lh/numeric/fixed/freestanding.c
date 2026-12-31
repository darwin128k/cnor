/**
 * @file
 * @brief Compile the numeric fixed contract with standard include paths disabled.
 */
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"

/**
 * @brief Exact widths follow the named limits.
 */
typedef char
    lh_test_fixed_freestanding_t[(sizeof(lh_int32_t) * LH_CHAR_BITS == LH_INT32_BITS) ? 1 : -1];
