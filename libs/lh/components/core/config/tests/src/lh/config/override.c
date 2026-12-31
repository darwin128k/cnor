/**
 * @file lh/config/override.c
 * @brief Verify that a standard version supplied by the build takes precedence.
 */
#include "lh/config.h"

/**
 * @brief Compare the configured standard with the supplied fixture value.
 * @return Zero for success.
 */
int
main(void)
{
    long standard = LH_CONFIG_C_STANDARD;
    return standard == 999999L ? 0 : 1;
}
