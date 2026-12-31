/**
 * @file
 * @brief Checked copy of one terminated string out of a user address space.
 */
#ifndef CNOR_USER_MEMORY_STRING_H
#define CNOR_USER_MEMORY_STRING_H

#include "cnor/process/pages.h"
#include "cnor/user/memory/read.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Copy user bytes up to and including the first zero byte.
 * Every byte is checked before it is read, so the string may end right before an
 * unmapped page. The caller holds the active address space stable.
 * @param[in] pages Trusted caller-owned mapped frame set.
 * @param[in] read Required native copy backend.
 * @param[in,out] context Trusted native backend context.
 * @param[in] address Untrusted 32-bit user virtual address.
 * @param[out] text Kernel-owned buffer, to be discarded after a failure.
 * @param[in] capacity Buffer size in bytes, including the terminating zero.
 * @return true only for a complete terminated string, which may be empty.
 */
lh_bool_t
cnor_user_memory_string(const cnor_process_pages_t *pages, cnor_user_read_fn_t read, void *context,
                        lh_u32_t address, char *text, lh_usize_t capacity);

#endif /* CNOR_USER_MEMORY_STRING_H */
