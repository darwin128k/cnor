/**
 * @file
 * @brief Optional ownership, initialization and rollback of private process frames.
 */
#ifndef CNOR_PROCESS_PAGES_H
#define CNOR_PROCESS_PAGES_H

#include "cnor/process/pages/state.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize an empty page set with no allocation.
 * @param[out] pages Inactive writable set with no live owned frames.
 * @param[in,out] physical Initialized allocator.
 * @param[in,out] space Initialized virtual space, exclusively used for these mappings.
 * @param[out] slots Writable ownership records, live until the set is empty.
 * @param[in] capacity Number of supplied records.
 * @param[in] fill Required whole-frame initialization backend.
 * @param[in,out] context Borrowed frame access state.
 * @return true if the input and page-size agreement are valid.
 *
 * All operations require serialized access with the destination user space
 * inactive. Allocator, space and slots remain live until all pages are released.
 */
cnor_bool_t
cnor_process_pages_init(cnor_process_pages_t *pages, cnor_physical_t *physical,
                        cnor_virtual_t *space, cnor_process_page_t *slots, cnor_size_t capacity,
                        cnor_process_fill_fn_t fill, void *context);

/**
 * @brief Allocate, initialize and map one private user page.
 * @param[in,out] pages Initialized ownership set.
 * @param[in] address Aligned virtual base, not previously mapped.
 * @param[in] writable Whether user writes are allowed.
 * @param[in] offset Offset of initialized bytes within page.
 * @param[in] source Borrowed bytes, NULL permitted only with zero count.
 * @param[in] count Initialized byte count.
 * @return true when frame initialization and mapping succeeded.
 *
 * If a post-allocation operation fails, the new frame remains tracked for
 * release. Call release to roll back the transaction; no mapped frame is freed.
 */
cnor_bool_t
cnor_process_pages_add(cnor_process_pages_t *pages, cnor_uint64_t address, cnor_bool_t writable,
                       cnor_size_t offset, const cnor_uint8_t *source, cnor_size_t count);

/**
 * @brief Check that one virtual byte belongs to a tracked live private mapping.
 * @param[in] pages Initialized private ownership set.
 * @param[in] address Virtual byte address.
 * @return true only when the actual user mapping matches the owned frame.
 */
cnor_bool_t
cnor_process_pages_owns(const cnor_process_pages_t *pages, cnor_uint64_t address);

/**
 * @brief Remove private user mappings and return their physical frames.
 * @param[in,out] pages Initialized set belonging to an inactive process.
 * @return true if all owned frames were released; false if retry is required.
 *
 * Failed unmaps retain both mapping and allocation. Failed releases retain
 * the allocation record. The operation may be retried without double-free.
 */
cnor_bool_t
cnor_process_pages_release(cnor_process_pages_t *pages);

#endif /* CNOR_PROCESS_PAGES_H */
