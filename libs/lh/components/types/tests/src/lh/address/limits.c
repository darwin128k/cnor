/**
 * @file
 * @brief Compile pointer-sized limits without the type declarations.
 */
#include "lh/address/limits.h"

#ifdef LH_ADDRESS_TYPES_H
#    error "Address limits must not import address types"

#endif /* LH_ADDRESS_TYPES_H */

/**
 * @brief The independently included address limits match the ABI provider.
 */
typedef char lh_test_address_limits_t
    [(LH_UINTPTR_MAX == LH_ABI_UINTPTR_MAX && LH_INTPTR_MAX == LH_ABI_INTPTR_MAX) ? 1 : -1];
