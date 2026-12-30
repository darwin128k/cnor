/**
 * @file
 * @brief CNOR native object-pointer integer representations.
 */
#ifndef CNOR_TYPES_ADDRESS_H
#define CNOR_TYPES_ADDRESS_H

#include "cnor/types/compiler.h"

/**
 * @brief Unsigned integer capable of an object-pointer round trip.
 */
typedef CNOR_ABI_UINTPTR_TYPE cnor_uintptr_t;

/**
 * @brief Signed integer capable of an object-pointer round trip.
 */
typedef CNOR_ABI_INTPTR_TYPE cnor_intptr_t;

/**
 * @brief Largest unsigned pointer-sized integer.
 */
#ifndef CNOR_UINTPTR_MAX
#    define CNOR_UINTPTR_MAX CNOR_ABI_UINTPTR_MAX

#endif /* CNOR_UINTPTR_MAX */

/**
 * @brief Largest signed pointer-sized integer.
 */
#ifndef CNOR_INTPTR_MAX
#    define CNOR_INTPTR_MAX CNOR_ABI_INTPTR_MAX

#endif /* CNOR_INTPTR_MAX */

/**
 * @brief Smallest signed pointer-sized integer.
 */
#ifndef CNOR_INTPTR_MIN
#    define CNOR_INTPTR_MIN (-CNOR_INTPTR_MAX - 1)

#endif /* CNOR_INTPTR_MIN */

/**
 * @brief Compile-time unsigned address width and maximum check.
 */
typedef char
    cnor_types_check_uintptr_t[(sizeof(cnor_uintptr_t) == sizeof(void *) &&
                                (cnor_uintptr_t)-1 > 0 && (cnor_uintptr_t)-1 == CNOR_UINTPTR_MAX)
                                   ? 1
                                   : -1];

/**
 * @brief Compile-time signed address width and range check.
 */
typedef char
    cnor_types_check_intptr_t[(sizeof(cnor_intptr_t) == sizeof(void *) && (cnor_intptr_t)-1 < 0 &&
                               (cnor_intptr_t)CNOR_INTPTR_MAX == CNOR_INTPTR_MAX &&
                               (cnor_intptr_t)CNOR_INTPTR_MIN == CNOR_INTPTR_MIN)
                                  ? 1
                                  : -1];

#endif /* CNOR_TYPES_ADDRESS_H */
