/**
 * @file
 * @brief multiboot independent address-space integration.
 */
#ifndef CNOR_X86_TARGET_SPACE_H
#define CNOR_X86_TARGET_SPACE_H

#include "cnor/memory/physical.h"
#include "cnor/types/boolean.h"

/**
 * @brief Test independent page-table roots, user execution and scalar IPC.
 * @param[in,out] physical Initialized physical allocator.
 * @return true after private mappings, protected user execution and message transfer pass.
 */
cnor_bool_t
cnor_qemu_space_test(cnor_physical_t *physical);

#endif /* CNOR_X86_TARGET_SPACE_H */
