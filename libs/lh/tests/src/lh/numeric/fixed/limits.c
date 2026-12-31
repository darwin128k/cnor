/**
 * @file
 * @brief Compile fixed integer limits without the type declarations.
 */
#include "lh/numeric/fixed/limits.h"

#ifdef LH_NUMERIC_FIXED_TYPES_H
#    error "Fixed limits must not import fixed types"

#endif /* LH_NUMERIC_FIXED_TYPES_H */

/**
 * @brief The literal constructor and fixed limits are usable on their own.
 */
typedef char
    lh_test_fixed_limits_t[(LH_CHAR_BITS == 8u && LH_UINT64_C(0xff) == LH_UINT8_MAX) ? 1 : -1];
