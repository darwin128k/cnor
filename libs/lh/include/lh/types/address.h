/**
 * @file
 * @brief LH native object-pointer integer representations.
 */
#ifndef LH_TYPES_ADDRESS_H
#define LH_TYPES_ADDRESS_H

#include "lh/types/compiler.h"

/**
 * @brief Unsigned integer capable of an object-pointer round trip.
 */
typedef LH_ABI_UINTPTR_TYPE lh_uintptr_t;

/**
 * @brief Signed integer capable of an object-pointer round trip.
 */
typedef LH_ABI_INTPTR_TYPE lh_intptr_t;

/**
 * @brief Largest unsigned pointer-sized integer.
 */
#ifndef LH_UINTPTR_MAX
#    define LH_UINTPTR_MAX LH_ABI_UINTPTR_MAX

#endif /* LH_UINTPTR_MAX */

/**
 * @brief Largest signed pointer-sized integer.
 */
#ifndef LH_INTPTR_MAX
#    define LH_INTPTR_MAX LH_ABI_INTPTR_MAX

#endif /* LH_INTPTR_MAX */

/**
 * @brief Smallest signed pointer-sized integer.
 */
#ifndef LH_INTPTR_MIN
#    define LH_INTPTR_MIN (-LH_INTPTR_MAX - 1)

#endif /* LH_INTPTR_MIN */

/**
 * @brief Compile-time unsigned address width and maximum check.
 */
typedef char lh_types_check_uintptr_t[(sizeof(lh_uintptr_t) == sizeof(void *) &&
                                       (lh_uintptr_t)-1 > 0 && (lh_uintptr_t)-1 == LH_UINTPTR_MAX)
                                          ? 1
                                          : -1];

/**
 * @brief Compile-time signed address width and range check.
 */
typedef char
    lh_types_check_intptr_t[(sizeof(lh_intptr_t) == sizeof(void *) && (lh_intptr_t)-1 < 0 &&
                             (lh_intptr_t)LH_INTPTR_MAX == LH_INTPTR_MAX &&
                             (lh_intptr_t)LH_INTPTR_MIN == LH_INTPTR_MIN)
                                ? 1
                                : -1];

#endif /* LH_TYPES_ADDRESS_H */
