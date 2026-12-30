/**
 * @file
 * @brief Independent source of complete bounded signed module bytes.
 */
#ifndef CNOR_DEVICE_CATALOG_SOURCE_H
#define CNOR_DEVICE_CATALOG_SOURCE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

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
typedef bool (*cnor_device_catalog_read_fn_t)(void *context, const char *locator, uint8_t *bytes,
                                              size_t capacity, size_t *size);

/**
 * @brief Replaceable source descriptor.
 */
struct cnor_device_catalog_source
{
    /**
     * @brief Required complete-read callback.
     */
    cnor_device_catalog_read_fn_t read;
    /**
     * @brief Borrowed caller-owned state.
     */
    void *context;
};
/**
 * @brief Alias for a catalog source descriptor.
 */
typedef struct cnor_device_catalog_source cnor_device_catalog_source_t;
#endif
