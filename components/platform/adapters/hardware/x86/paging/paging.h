/**
 * @file
 * @brief Legacy x86 implementation of the virtual memory contract.
 */
#ifndef CNOR_X86_PAGING_H
#define CNOR_X86_PAGING_H

#include "adapters/hardware/x86/paging/state.h"
#include "cnor/memory/virtual/backend.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize one inactive native address space.
 * @param[out] state Writable native state.
 * @param[out] backend Writable portable descriptor.
 * @param[out] directory Aligned identity-addressable directory page.
 * @param[out] tables Aligned identity-addressable contiguous page-table pool.
 * @param[in] capacity Number of table pages in the pool.
 * @return true on valid, disjoint storage; false otherwise.
 *
 * The storage must remain reserved for the lifetime of the space.
 * Caller must serialize and not initialize a currently active directory.
 */
cnor_bool_t
cnor_x86_paging_init(cnor_x86_paging_t *state, cnor_virtual_backend_t *backend,
                     volatile cnor_uint32_t *directory, volatile cnor_uint32_t *tables,
                     cnor_size_t capacity);

/**
 * @brief Activate the prepared space on this CPU.
 * @param[in,out] state Initialized inactive address space.
 * @return true on activation, false for null or already active state.
 *
 * Requires paging disabled, masked interrupts, identity-mapped executing code,
 * stack, GDT, IDT and all directory/table storage. No fault recovery exists.
 */
cnor_bool_t
cnor_x86_paging_activate(cnor_x86_paging_t *state);

/**
 * @brief Return to physical addressing on this CPU.
 * @param[in,out] state Active space, or NULL/inactive for no action.
 *
 * Caller must execute with identity-mapped code and stack and masked IRQs.
 */
void
cnor_x86_paging_deactivate(cnor_x86_paging_t *state);
/**
 * @brief Select another initialized native address space.
 * @param[in,out] previous Active native state, or NULL for flat addressing.
 * @param[in,out] next Inactive native state, or NULL to disable paging.
 * @return true after switching, false if the states are inconsistent.
 *
 * Requires masked interrupts and the executing supervisor environment
 * identity mapped in both spaces.
 */
cnor_bool_t
cnor_x86_paging_select(void *previous, void *next);
/**
 * @brief Update write permission of an active supervisor identity page in place.
 * The caller owns the exclusive mapping and must ensure there are no writable aliases.
 * Legacy paging does not provide non-executable staging.
 * @param[in,out] state Active native address space.
 * @param[in] address Aligned identity-mapped page address.
 * @param[in] writable Desired supervisor write permission.
 * @return true on success, false without changing the mapping otherwise.
 */
cnor_bool_t
cnor_x86_paging_protect_identity(cnor_x86_paging_t *state, cnor_uint32_t address,
                                 cnor_bool_t writable);

#endif /* CNOR_X86_PAGING_H */
