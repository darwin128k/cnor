/**
 * @file
 * @brief Compile the null contract with standard include paths disabled.
 */
#include "lh/null.h"

/**
 * @brief Convert the null constant to an object pointer.
 * @return A null object pointer.
 */
const void *
lh_test_null_freestanding(void)
{
    return LH_NULL;
}
