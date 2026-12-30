/**
 * @file
 * @brief Trusted, stable, executable read-only mapping descriptor.
 */
#ifndef CNOR_XIP_STATE_H
#define CNOR_XIP_STATE_H

#include "cnor/types/address.h"
#include "cnor/types/size.h"

/**
 * @brief Fixed executable mapping established by a trusted platform provider.
 * The provider guarantees instruction visibility, immutability and readable/executable
 * access for the entire lifetime of users. No copy, remap or write is permitted.
 * This descriptor is not a loader, authentication result or arbitrary pointer proof.
 */
struct cnor_xip
{
    /**
     * @brief First native byte address; address zero is representable.
     */
    cnor_uintptr_t base;
    /**
     * @brief Nonzero mapped extent in bytes.
     */
    cnor_size_t length;
    /**
     * @brief Nonzero power-of-two minimum instruction entry alignment in bytes.
     */
    cnor_size_t alignment;
};
/**
 * @brief Alias for the executable mapping descriptor.
 */
typedef struct cnor_xip cnor_xip_t;

#endif /* CNOR_XIP_STATE_H */
