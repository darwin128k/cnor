/**
 * @file
 * @brief Validate complete private user ranges before a bounded kernel copy.
 */
#ifndef CNOR_USER_MEMORY_H
#define CNOR_USER_MEMORY_H
#include "cnor/user/memory/read.h"
#include "cnor/process/pages.h"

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
bool
cnor_user_memory_read(const cnor_process_pages_t *pages, cnor_user_read_fn_t read, void *context,
                      uint32_t address, uint8_t *destination, size_t size);
#endif
