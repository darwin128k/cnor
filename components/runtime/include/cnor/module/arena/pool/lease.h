/**
 * @file
 * @brief Identity-bound reservation of one executable arena.
 */
#ifndef CNOR_MODULE_ARENA_POOL_LEASE_H
#define CNOR_MODULE_ARENA_POOL_LEASE_H

#include "cnor/types/size.h"

struct cnor_module_arena_pool;

/**
 * @brief Stable caller-owned reservation; initialize pool to null.
 * Do not copy or move an active lease.
 */
struct cnor_module_arena_pool_lease
{
    /**
     * @brief Owning pool, null when released.
     */
    struct cnor_module_arena_pool *pool;
    /**
     * @brief Reserved slot index.
     */
    cnor_size_t index;
};
/**
 * @brief Alias for one exclusive reservation.
 */
typedef struct cnor_module_arena_pool_lease cnor_module_arena_pool_lease_t;

#endif /* CNOR_MODULE_ARENA_POOL_LEASE_H */
