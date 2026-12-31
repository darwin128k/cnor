/**
 * @file
 * @brief Native filesystem close callback.
 */
#ifndef CNOR_FS_CLOSE_H
#define CNOR_FS_CLOSE_H

#include "lh/numeric/fixed/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Close one live native open cookie.
 * @param[in,out] context Serialized filesystem state.
 * @param[in] file Native open cookie.
 * @return true when released, false when the close must be retried.
 */
typedef lh_bool_t (*cnor_fs_close_fn_t)(void *context, lh_uint32_t file);

#endif /* CNOR_FS_CLOSE_H */
