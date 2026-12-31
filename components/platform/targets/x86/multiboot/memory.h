/**
 * @file
 * @brief QEMU physical page allocator integration test.
 */
#ifndef CNOR_QEMU_MEMORY_H
#define CNOR_QEMU_MEMORY_H

#include "cnor/boot/info.h"
#include "cnor/memory/physical.h"
#include "adapters/boot/multiboot/storage.h"
#include "cnor/types/boolean.h"

/**
 * @brief Allocate, touch and release actual guest physical pages.
 * @param[in] boot Valid normalized boot information.
 * @param[in] storage Consumed Multiboot metadata spans to exclude.
 * @param[out] state Initialized physical allocator, valid after success.
 * @return true when the bare-metal write/read/reuse checks succeed.
 *
 * Requires the target's flat, paging-disabled address space and masked IRQs.
 */
cnor_bool_t
cnor_qemu_memory_test(const cnor_boot_info_t *boot, const cnor_multiboot_storage_t *storage,
                      cnor_physical_t *state);

#endif /* CNOR_QEMU_MEMORY_H */
