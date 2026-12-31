/**
 * @file
 * @brief Independent source of complete bounded signed module bytes.
 */
#ifndef CNOR_MODULE_SOURCE_H
#define CNOR_MODULE_SOURCE_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Read a whole image and finish source access before returning success.
 * No pointer into source storage may be retained by the caller.
 * On failure no bytes are consumed by the loader. Any pending source cleanup
 * remains the source adapter's responsibility.
 * @param[in,out] context Caller-owned source adapter state.
 * @param[in] locator Trusted terminated source locator.
 * @param[out] bytes Exclusive writable buffer.
 * @param[in] capacity Buffer size in bytes.
 * @param[out] size Exact byte count on success, unchanged on failure.
 * @return true only after a complete nonempty bounded read and source close.
 */
typedef lh_bool_t (*cnor_module_source_read_fn_t)(void *context, const char *locator,
                                                  lh_u8_t *bytes, lh_usize_t capacity,
                                                  lh_usize_t *size);

/**
 * @brief Replaceable source descriptor.
 */
struct cnor_module_source
{
    /**
     * @brief Required complete-read callback.
     */
    cnor_module_source_read_fn_t read;
    /**
     * @brief Borrowed caller-owned state.
     */
    void *context;
};
/**
 * @brief Alias for a module source descriptor.
 */
typedef struct cnor_module_source cnor_module_source_t;

#endif /* CNOR_MODULE_SOURCE_H */
