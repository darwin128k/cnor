/**
 * @file
 * @brief Native checked-user-memory write backend.
 */
#ifndef CNOR_USER_MEMORY_WRITE_H
#define CNOR_USER_MEMORY_WRITE_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Copy kernel bytes to a preflighted active writable user range.
 * Caller retains the mappings and serializes against teardown.
 * @param[in,out] context Trusted native copy context.
 * @param[in] address Validated writable user virtual address.
 * @param[in] source Kernel-owned readable bytes.
 * @param[in] size Nonzero byte count.
 * @return true on successful copy; failure may partially change user bytes.
 */
typedef cnor_bool_t (*cnor_user_write_fn_t)(void *context, cnor_uint32_t address,
                                            const cnor_uint8_t *source, cnor_size_t size);

#endif /* CNOR_USER_MEMORY_WRITE_H */
