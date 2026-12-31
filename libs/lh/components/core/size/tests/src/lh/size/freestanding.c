/**
 * @file
 * @brief Compile the size contract with standard include paths disabled.
 */
#include "lh/size/types.h"
#include "lh/size/limits.h"

/**
 * @brief The native size type is the type of sizeof.
 */
typedef char lh_test_size_freestanding_t[(sizeof(lh_size_t) == sizeof(sizeof(0))) ? 1 : -1];
