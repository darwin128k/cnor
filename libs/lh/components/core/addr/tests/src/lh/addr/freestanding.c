/**
 * @file
 * @brief Compile the addr contract with standard include paths disabled.
 */
#include "lh/addr/types.h"
#include "lh/addr/limits.h"

/**
 * @brief Convert an address without a hosted integer header.
 * @param[in] address Object-pointer representation.
 * @return The designated object pointer.
 */
const void *
lh_test_addr_freestanding(lh_uintptr_t address)
{
    return (const void *)address;
}
