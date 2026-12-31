/**
 * @file
 * @brief Native checked-user-memory write backend.
 */
#ifndef CNOR_USER_MEMORY_WRITE_H
#define CNOR_USER_MEMORY_WRITE_H

#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Copy kernel bytes to a preflighted active writable user range.
 * Caller retains the mappings and serializes against teardown.
 * @param[in,out] context Trusted native copy context.
 * @param[in] address Validated writable user virtual address.
 * @param[in] source Kernel-owned readable bytes.
 * @param[in] size Nonzero byte count.
 * @return true on successful copy; failure may partially change user bytes.
 */
typedef lh_bool_t (*cnor_user_write_fn_t)(void *context, lh_uint32_t address,
                                          const lh_uint8_t *source, lh_size_t size);

#endif /* CNOR_USER_MEMORY_WRITE_H */
