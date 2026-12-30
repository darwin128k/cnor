/**
 * @file
 * @brief QEMU virtual address-space integration test.
 */
#ifndef CNOR_QEMU_VIRTUAL_H
#define CNOR_QEMU_VIRTUAL_H

#include "cnor/memory/physical.h"
#include "cnor/types/boolean.h"

/**
 * @brief Activate paging and verify the same RAM through different virtual addresses.
 * @param[in,out] physical Initialized allocator with at least two free pages.
 * @return true after translation, remapping and cleanup succeed.
 *
 * Starts and ends with paging disabled, with all interrupts masked.
 */
cnor_bool_t
cnor_qemu_virtual_test(cnor_physical_t *physical);

#endif /* CNOR_QEMU_VIRTUAL_H */
