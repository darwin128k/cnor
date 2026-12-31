/**
 * @file
 * @brief Native checked-user-memory read backend.
 */
#ifndef CNOR_USER_MEMORY_READ_H
#define CNOR_USER_MEMORY_READ_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Copy bytes from the active trusted address-space mapping.
 * The caller has already checked every source page and retains the mapping.
 * @param[in,out] context Trusted native copy context.
 * @param[in] address Validated user virtual address.
 * @param[out] destination Kernel-owned writable buffer.
 * @param[in] size Nonzero byte count.
 * @return true when copied, false for native transfer failure.
 */
typedef lh_bool_t (*cnor_user_read_fn_t)(void *context, lh_u32_t address, lh_u8_t *destination,
                                         lh_usize_t size);

#endif /* CNOR_USER_MEMORY_READ_H */
