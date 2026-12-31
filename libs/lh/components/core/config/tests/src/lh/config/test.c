/**
 * @file lh/config/test.c
 * @brief Verify the detected C standard and its named reference values.
 */
#include "lh/config.h"

/**
 * @brief Compare the configured standard with the compiler's own report.
 * @return Zero for success.
 */
int
main(void)
{
    long standard = LH_CONFIG_C_STANDARD;
    long unknown = LH_CONFIG_C_STANDARD_UNKNOWN;
    long c99 = LH_CONFIG_C99_STANDARD;
    if (unknown != 0L || c99 != 199901L)
    {
        return 1;
    }
#ifdef __STDC_VERSION__
    return standard == __STDC_VERSION__ && standard >= c99 ? 0 : 2;
#else
    return standard == unknown ? 0 : 3;

#endif /* __STDC_VERSION__ */
}
