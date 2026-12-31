/**
 * @file
 * @brief Verify the null contract against the hosted compiler ABI.
 */
#include "lh/null.h"
#include <stddef.h>
#include <stdio.h>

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
    unsigned char *pointer = LH_NULL;
    int (*function)(void) = LH_NULL;
    CHECK(pointer == NULL && function == NULL);
    return 0;
}
