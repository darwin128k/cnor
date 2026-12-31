/**
 * @file
 * @brief Caller-supplied independent code-region configuration and ownership.
 */
#ifndef CNOR_MODULE_ARENA_POOL_SLOT_H
#define CNOR_MODULE_ARENA_POOL_SLOT_H

#include "cnor/module/arena.h"
#include "cnor/module/arena/pool/lease.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief One exclusive region with a region-specific stable protection backend.
 * Only bytes, capacity and backend are configured by the caller before initialization.
 * Arena and owner are initialized to zero and subsequently maintained by the pool.
 */
struct cnor_module_arena_pool_slot
{
    /**
     * @brief Exclusive region address.
     */
    lh_u8_t *bytes;
    /**
     * @brief Exclusive region extent in bytes.
     */
    lh_usize_t capacity;
    /**
     * @brief Borrowed backend controlling exactly this region.
     */
    const cnor_module_arena_backend_t *backend;
    /**
     * @brief Internal code lifecycle, not independently accessed by the caller.
     */
    cnor_module_arena_t arena;
    /**
     * @brief Exact active lease address, or null.
     */
    cnor_module_arena_pool_lease_t *owner;
};
/**
 * @brief Alias for one pool region.
 */
typedef struct cnor_module_arena_pool_slot cnor_module_arena_pool_slot_t;

#endif /* CNOR_MODULE_ARENA_POOL_SLOT_H */
