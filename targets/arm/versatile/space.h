/**
 * @file
 * @brief versatile independent address-space integration.
 */
#ifndef CNOR_ARM_TARGET_SPACE_H
#define CNOR_ARM_TARGET_SPACE_H
#include "cnor/memory/physical.h"

/**
 * @brief Test independent native page-table roots and private mappings.
 * @param[in,out] physical Initialized physical allocator.
 * @return true after both spaces preserve their own physical data.
 */
bool
cnor_versatile_space_test(cnor_physical_t *physical);
#endif
