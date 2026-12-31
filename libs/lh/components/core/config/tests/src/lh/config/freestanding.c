/**
 * @file
 * @brief Compile the config contract with standard include paths disabled.
 */
#include "lh/config.h"

/**
 * @brief The language standard is unknown or at least C99.
 */
typedef char lh_test_config_freestanding_t[(LH_CONFIG_C_STANDARD == LH_CONFIG_C_STANDARD_UNKNOWN ||
                                            LH_CONFIG_C_STANDARD >= LH_CONFIG_C99_STANDARD)
                                               ? 1
                                               : -1];
