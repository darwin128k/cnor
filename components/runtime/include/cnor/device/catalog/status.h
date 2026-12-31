/**
 * @file
 * @brief Explicit driver catalog activation and teardown outcomes.
 */
#ifndef CNOR_DEVICE_CATALOG_STATUS_H
#define CNOR_DEVICE_CATALOG_STATUS_H

/**
 * @brief Catalog operation outcome.
 */
enum cnor_device_catalog_status
{
    /**
     * @brief Operation succeeded.
     */
    CNOR_CATALOG_OK = 0,
    /**
     * @brief Invalid input or copied state.
     */
    CNOR_CATALOG_INVALID,
    /**
     * @brief No authorized compatible entry.
     */
    CNOR_CATALOG_NO_MATCH,
    /**
     * @brief Ambiguous best matching entry.
     */
    CNOR_CATALOG_AMBIGUOUS,
    /**
     * @brief Owned instance, live external lease or callback in progress.
     */
    CNOR_CATALOG_BUSY,
    /**
     * @brief Source failed to provide a complete image.
     */
    CNOR_CATALOG_SOURCE_FAILED,
    /**
     * @brief Signature, signer or module identity rejected.
     */
    CNOR_CATALOG_AUTH_FAILED,
    /**
     * @brief Module could not be activated.
     */
    CNOR_CATALOG_LOAD_FAILED,
    /**
     * @brief Required driver capability or device probe failed.
     */
    CNOR_CATALOG_BIND_FAILED,
    /**
     * @brief Cleanup is pending; retain the instance and retry detach.
     */
    CNOR_CATALOG_CLEANUP_FAILED
};
/**
 * @brief Alias for a catalog operation outcome.
 */
typedef enum cnor_device_catalog_status cnor_device_catalog_status_t;

#endif /* CNOR_DEVICE_CATALOG_STATUS_H */
