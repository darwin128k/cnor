/**
 * @file
 * @brief Verify the size contract against the hosted compiler ABI.
 */
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/**
 * @brief The pair of declarations must denote the same C function type.
 * @param[in] size Native byte count.
 * @param[in] difference Pointer difference.
 */
void
lh_size_native_identity(size_t *size, ptrdiff_t *difference);

/**
 * @brief Redeclare the reference prototype with LH types to detect ABI incompatibility.
 * @param[in] size Native byte count.
 * @param[in] difference Pointer difference.
 */
void
lh_size_native_identity(lh_size_t *size, lh_ptrdiff_t *difference);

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
    CHECK(LH_SIZE_MAX == SIZE_MAX && LH_PTRDIFF_MAX == PTRDIFF_MAX &&
          LH_PTRDIFF_MIN == PTRDIFF_MIN);
    unsigned char bytes[8];
    lh_size_t size = sizeof(bytes);
    lh_ptrdiff_t difference = &bytes[0] - &bytes[7];
    CHECK(size == 8 && difference == -7);
    return 0;
}
