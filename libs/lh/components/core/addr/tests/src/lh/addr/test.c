/**
 * @file
 * @brief Verify the addr contract against the hosted compiler ABI.
 */
#include "lh/addr/types.h"
#include "lh/addr/limits.h"
#include "lh/addr/width.h"
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

/**
 * @brief The pair of declarations must denote the same C function type.
 * @param[in] address Unsigned object-pointer representation.
 * @param[in] signed_address Signed object-pointer representation.
 */
void
lh_addr_native_identity(uintptr_t *address, intptr_t *signed_address);

/**
 * @brief Redeclare the reference prototype with LH types to detect ABI incompatibility.
 * @param[in] address Unsigned object-pointer representation.
 * @param[in] signed_address Signed object-pointer representation.
 */
void
lh_addr_native_identity(lh_uintptr_t *address, lh_intptr_t *signed_address);

/**
 * @brief Report a failed test assertion.
 * @param[in] condition Test assertion.
 */
#ifndef CHECK
#    define CHECK(condition)                                                                       \
        do                                                                                         \
        {                                                                                          \
            if (!(condition))                                                                      \
            {                                                                                      \
                fprintf(stderr, "line %d: %s\n", __LINE__, #condition);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Verify values, limits and representation.
 * @return Zero for success.
 */
int
main(void)
{
    CHECK(LH_UINTPTR_MAX == UINTPTR_MAX && LH_INTPTR_MAX == INTPTR_MAX &&
          LH_INTPTR_MIN == INTPTR_MIN);
    CHECK(LH_POINTER_ACTUAL_BITS == sizeof(void *) * CHAR_BIT);
    CHECK(LH_POINTER_BITS == LH_POINTER_BITS_AUTO || LH_POINTER_BITS == LH_POINTER_ACTUAL_BITS);
    unsigned char object = 0x5a;
    lh_uintptr_t address = (lh_uintptr_t)&object;
    lh_intptr_t signed_address = (lh_intptr_t)&object;
    CHECK(*(unsigned char *)address == 0x5a && (void *)signed_address == &object);
    return 0;
}
