/**
 * @file
 * @brief Verify the bool contract against the hosted compiler ABI.
 */
#include "lh/bool.h"
#include <stdbool.h>
#include <stdio.h>

/**
 * @brief The pair of declarations must denote the same C function type.
 * @param[in] logical Logical value.
 */
void
lh_bool_native_identity(bool *logical);

/**
 * @brief Redeclare the reference prototype with LH types to detect ABI incompatibility.
 * @param[in] logical Logical value.
 */
void
lh_bool_native_identity(lh_bool_t *logical);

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
    lh_bool_t logical = 27;
    CHECK(logical == LH_TRUE && logical == true);
    logical = -3;
    CHECK(logical == LH_TRUE);
    logical = 0;
    CHECK(logical == LH_FALSE && logical == false);
    return 0;
}
