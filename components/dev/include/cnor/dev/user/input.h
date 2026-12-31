/**
 * @file
 * @brief Native input capability bridge for unprivileged scalar calls.
 */
#ifndef CNOR_DEV_USER_INPUT_H
#define CNOR_DEV_USER_INPUT_H

#include "cnor/user/service/invoke.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Consume one normalized key event, without exposing native pointers.
 * @param[in,out] context Unused operation state.
 * @param[in] provider Leased cnor.input.source v1 interface.
 * @param[in] argument Must be zero.
 * @return Packed event, explicit loss indication, unavailable or denied.
 */
cnor_syscall_result_t
cnor_dev_user_input(void *context, const void *provider, lh_u32_t argument);

#endif /* CNOR_DEV_USER_INPUT_H */
