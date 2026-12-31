/**
 * @file
 * @brief Trusted, stable, executable read-only mapping descriptor.
 */
#ifndef CNOR_DEV_XIP_STATE_H
#define CNOR_DEV_XIP_STATE_H

#include "lh/addr/types.h"
#include "lh/size/types.h"

/**
 * @brief Fixed executable mapping established by a trusted platform provider.
 * The provider guarantees instruction visibility, immutability and readable/executable
 * access for the entire lifetime of users. No copy, remap or write is permitted.
 * This descriptor is not a loader, authentication result or arbitrary pointer proof.
 */
struct cnor_dev_xip
{
    /**
     * @brief First native byte address; address zero is representable.
     */
    lh_uintptr_t base;
    /**
     * @brief Nonzero mapped extent in bytes.
     */
    lh_size_t length;
    /**
     * @brief Nonzero power-of-two minimum instruction entry alignment in bytes.
     */
    lh_size_t alignment;
};
/**
 * @brief Alias for the executable mapping descriptor.
 */
typedef struct cnor_dev_xip cnor_dev_xip_t;

#endif /* CNOR_DEV_XIP_STATE_H */
