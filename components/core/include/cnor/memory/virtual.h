/**
 * @file
 * @brief Portable mapping, unmapping and address translation contract.
 */
#ifndef CNOR_MEMORY_VIRTUAL_H
#define CNOR_MEMORY_VIRTUAL_H

#include "cnor/memory/virtual/state.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize an address-space interface.
 * @param[out] space Writable address-space state.
 * @param[in] page_size Nonzero power-of-two page size in bytes.
 * @param[in] backend Borrowed backend descriptor with all required operations.
 * @return true for valid input, false otherwise.
 *
 * Does not activate hardware or allocate physical frames.
 */
cnor_bool_t
cnor_virtual_init(cnor_virtual_t *space, cnor_uint32_t page_size,
                  const cnor_virtual_backend_t *backend);

/**
 * @brief Map one aligned supervisor-only physical page at an aligned virtual address.
 * @param[in,out] space Initialized address space, exclusively accessed.
 * @param[in] virtual_base Virtual page base.
 * @param[in] physical_base Physical page base owned or explicitly borrowed by the caller.
 * @param[in] writable Whether writes through the mapping are permitted.
 * @return true on success, false for unaligned, occupied or unsupported addresses.
 */
cnor_bool_t
cnor_virtual_map(cnor_virtual_t *space, cnor_uint64_t virtual_base, cnor_uint64_t physical_base,
                 cnor_bool_t writable);

/**
 * @brief Map one readable user-mode page without replacing an existing entry.
 * @param[in,out] space Initialized address space, exclusively accessed.
 * @param[in] virtual_base Aligned virtual page base.
 * @param[in] physical_base Aligned physical page owned or borrowed by the caller.
 * @param[in] writable Whether user-mode writes through the mapping are permitted.
 * @return true on success, false for unaligned, occupied or unsupported addresses.
 */
cnor_bool_t
cnor_virtual_map_user(cnor_virtual_t *space, cnor_uint64_t virtual_base,
                      cnor_uint64_t physical_base, cnor_bool_t writable);

/**
 * @brief Remove an aligned mapping without releasing its physical page.
 * @param[in,out] space Initialized address space, exclusively accessed.
 * @param[in] virtual_base Mapped virtual page base.
 * @return true on success, false if invalid or not mapped.
 */
cnor_bool_t
cnor_virtual_unmap(cnor_virtual_t *space, cnor_uint64_t virtual_base);

/**
 * @brief Translate an arbitrary virtual byte address.
 * @param[in] space Initialized address space, serialized by caller.
 * @param[in] address Virtual byte address.
 * @param[out] mapping Writable result; unchanged on failure.
 * @return true for a mapped address, false for an absent or unsupported translation.
 */
cnor_bool_t
cnor_virtual_lookup(const cnor_virtual_t *space, cnor_uint64_t address,
                    cnor_virtual_mapping_t *mapping);
/**
 * @brief Inspect the initialized space's mapping granularity.
 * @param[in] space Initialized virtual address space.
 * @return Page size in bytes, zero for NULL.
 */
cnor_uint32_t
cnor_virtual_page_size(const cnor_virtual_t *space);

#endif /* CNOR_MEMORY_VIRTUAL_H */
