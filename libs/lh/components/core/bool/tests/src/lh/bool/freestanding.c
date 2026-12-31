/**
 * @file
 * @brief Compile the bool contract with standard include paths disabled.
 */
#include "lh/bool.h"

/**
 * @brief The logical type holds exactly the two named values.
 */
typedef char lh_test_bool_freestanding_t[((lh_bool_t)2 == LH_TRUE && !LH_FALSE) ? 1 : -1];
