/**
 * @file
 * @brief Validate complete private user ranges before a bounded kernel copy.
 */
#ifndef CNOR_USER_MEMORY_H
#define CNOR_USER_MEMORY_H

#include "cnor/user/memory/read.h"
#include "cnor/user/memory/write.h"
#include "cnor/process/pages.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Preflight every page of a nonempty private user range.
 * Caller keeps the mapping stable throughout subsequent native access.
 * @param[in] pages Trusted caller-owned page set.
 * @param[in] address Untrusted 32-bit virtual byte address.
 * @param[in] size Nonzero byte count.
 * @param[in] writable Whether user write permission is required.
 * @return true only when every byte belongs to a live owned permitted mapping.
 */
cnor_bool_t
cnor_user_memory_validate(const cnor_process_pages_t *pages, cnor_uint32_t address,
                          cnor_size_t size, cnor_bool_t writable);

/**
 * @brief Copy readable bytes only from the caller's owned user mappings.
 * Caller holds the active address space stable and serializes against teardown.
 * Backend failure may change the kernel buffer, which must then be discarded.
 * @param[in] pages Trusted caller-owned mapped frame set.
 * @param[in] read Required native copy backend.
 * @param[in,out] context Trusted backend context.
 * @param[in] address Untrusted 32-bit user virtual address.
 * @param[out] destination Kernel-owned buffer of size bytes.
 * @param[in] size Nonzero bounded byte count chosen by the kernel.
 * @return true after successful copy; invalid ranges never call the backend.
 */
cnor_bool_t
cnor_user_memory_read(const cnor_process_pages_t *pages, cnor_user_read_fn_t read, void *context,
                      cnor_uint32_t address, cnor_uint8_t *destination, cnor_size_t size);
/**
 * @brief Copy kernel bytes only into the caller's owned writable user mappings.
 * Caller keeps the active root stable and serializes against teardown.
 * @param[in] pages Trusted caller-owned mapped frame set.
 * @param[in] write Required native copy backend.
 * @param[in,out] context Trusted native backend context.
 * @param[in] address Untrusted 32-bit destination address.
 * @param[in] source Readable kernel-owned buffer of size bytes.
 * @param[in] size Nonzero bounded byte count chosen by the kernel.
 * @return true on successful copy; invalid ranges never call the backend.
 */
cnor_bool_t
cnor_user_memory_write(const cnor_process_pages_t *pages, cnor_user_write_fn_t write, void *context,
                       cnor_uint32_t address, const cnor_uint8_t *source, cnor_size_t size);

#endif /* CNOR_USER_MEMORY_H */
