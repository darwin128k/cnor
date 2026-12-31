/**
 * @file
 * @brief Compile native size limits without the type declarations.
 */
#include "lh/size/limits.h"

#ifdef LH_SIZE_TYPES_H
#    error "Size limits must not import size types"

#endif /* LH_SIZE_TYPES_H */

/**
 * @brief The independently included size limits match the ABI provider.
 */
typedef char lh_test_size_limits_t[(LH_SIZE_MAX == LH_COMPILER_ABI_SIZE_MAX &&
                                    LH_PTRDIFF_MAX == LH_COMPILER_ABI_PTRDIFF_MAX)
                                       ? 1
                                       : -1];
