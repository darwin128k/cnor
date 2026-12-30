/**
 * @file
 * @brief Shared hardware test of independent address spaces.
 */
#ifndef CNOR_QEMU_MEMORY_SPACE_H
#define CNOR_QEMU_MEMORY_SPACE_H

#include "cnor/memory/physical.h"
#include "cnor/memory/virtual.h"
#include "cnor/memory/space.h"
#include "cnor/types/boolean.h"

/**
 * @brief Verify two independent mappings at an identical virtual address.
 * @param[in,out] physical Initialized allocator.
 * @param[in,out] first_space Initialized space with supervisor image mapped.
 * @param[in,out] second_space Independent space with the same supervisor image mapped.
 * @param[in,out] first Native context backing the first space.
 * @param[in,out] second Native context backing the second space.
 * @param[in] select Native address-space selection operation.
 * @return true when switching preserves the private data in both spaces.
 *
 * Requires flat addressing on entry, masked interrupts, and both native
 * spaces reserved and identity accessible. Returns to flat addressing.
 */
cnor_bool_t
cnor_qemu_space_probe(cnor_physical_t *physical, cnor_virtual_t *first_space,
                      cnor_virtual_t *second_space, void *first, void *second,
                      cnor_space_select_fn_t select);

#endif /* CNOR_QEMU_MEMORY_SPACE_H */
