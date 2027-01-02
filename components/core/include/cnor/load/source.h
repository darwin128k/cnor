/**
 * @file
 * @brief Format-independent source of complete bounded image bytes.
 */
#ifndef CNOR_LOAD_SOURCE_H
#define CNOR_LOAD_SOURCE_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @typedef cnor_load_source_read_fn_t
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
typedef lh_bool_t (*cnor_load_source_read_fn_t)(void *context, const char *locator, lh_u8_t *bytes,
                                                lh_usize_t capacity, lh_usize_t *size);

/**
 * @brief Replaceable source descriptor.
 */
struct cnor_load_source
{
    /**
     * @brief Required complete-read callback.
     */
    cnor_load_source_read_fn_t read;
    /**
     * @brief Borrowed caller-owned state.
     */
    void *context;
};

/**
 * @typedef cnor_load_source_t
 * @brief Alias for a complete image source descriptor.
 */
typedef struct cnor_load_source cnor_load_source_t;

/**
 * @brief Read a complete image through a checked source contract.
 * Bytes may change on failure; callers must disregard them.
 * @param[in] source Borrowed descriptor with a live callback.
 * @param[in] locator Trusted nonempty terminated locator.
 * @param[out] bytes Exclusive writable buffer.
 * @param[in] capacity Buffer size in bytes.
 * @param[out] size Exact count on success, unchanged on failure.
 * @return true only when the callback completes and reports a nonzero bounded count.
 */
lh_bool_t
cnor_load_source_read(const cnor_load_source_t *source, const char *locator, lh_u8_t *bytes,
                      lh_usize_t capacity, lh_usize_t *size);

#endif /* CNOR_LOAD_SOURCE_H */
