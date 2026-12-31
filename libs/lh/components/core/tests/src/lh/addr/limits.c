/**
 * @file
 * @brief Compile pointer-sized limits without the type declarations.
 */
#include "lh/addr/limits.h"

#ifdef LH_ADDR_TYPES_H
#    error "Address limits must not import address types"

#endif /* LH_ADDR_TYPES_H */

/**
 * @brief The independently included address limits match the ABI provider.
 */
typedef char lh_test_addr_limits_t[(LH_UINTPTR_MAX == LH_COMPILER_ABI_UINTPTR_MAX &&
                                    LH_INTPTR_MAX == LH_COMPILER_ABI_INTPTR_MAX)
                                       ? 1
                                       : -1];
