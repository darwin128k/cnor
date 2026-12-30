/**
 * @file
 * @brief Bounded, platform-independent physical page allocation.
 */
#ifndef CNOR_MEMORY_PHYSICAL_H
#define CNOR_MEMORY_PHYSICAL_H

#include "cnor/memory/physical/config.h"
#include "cnor/memory/physical/state.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize page state using a verified map and exclusion spans.
 * @param[out] state Writable allocator state, valid only after success.
 * @param[out] pages Writable slot storage, disjoint from state and inputs.
 * @param[in] capacity Number of supplied slots.
 * @param[in] config Valid readable arena configuration and exclusion list.
 * @return true on success, false for invalid input or insufficient storage.
 *
 * No physical address is dereferenced. Map and exclusion data are not retained;
 * the slot storage must outlive the allocator. Ranges and reservations must
 * account for every live object, including allocator storage and the kernel.
 */
cnor_bool_t
cnor_physical_init(cnor_physical_t *state, cnor_physical_page_t *pages, cnor_size_t capacity,
                   const cnor_physical_config_t *config);

/**
 * @brief Allocate one free physical page in ascending address order.
 * @param[in,out] state Initialized allocator, exclusively accessed.
 * @param[out] address Writable result, unchanged on failure.
 * @return true on allocation, false if no page is available or arguments are null.
 *
 * The result is a physical address, not a dereferenceable pointer.
 */
cnor_bool_t
cnor_physical_allocate(cnor_physical_t *state, cnor_uint64_t *address);

/**
 * @brief Return a previously allocated page to the allocator.
 * @param[in,out] state Initialized allocator, exclusively accessed.
 * @param[in] address Exact physical page base, owned by this caller.
 * @return true on release, false for misalignment, out-of-range or unallocated state.
 *
 * The caller must stop using the page before releasing it.
 */
cnor_bool_t
cnor_physical_release(cnor_physical_t *state, cnor_uint64_t address);
/**
 * @brief Inspect the initialized allocator's page size without exposing state.
 * @param[in] state Initialized allocator.
 * @return Page size in bytes, zero for NULL.
 */
cnor_uint32_t
cnor_physical_page_size(const cnor_physical_t *state);

#endif /* CNOR_MEMORY_PHYSICAL_H */
