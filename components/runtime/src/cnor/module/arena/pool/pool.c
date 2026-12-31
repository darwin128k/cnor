/**
 * @file
 * @brief Bounded exclusive code reservations and retry-safe release.
 */
#include "cnor/module/arena/pool.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Check stable pool identity.
 * @param[in] pool Candidate registry.
 * @return true when initialized at this address.
 */
static cnor_bool_t
valid(const cnor_module_arena_pool_t *pool)
{
    return pool && pool->self == pool && pool->slots && pool->count;
}

/**
 * @brief Resolve only an exact live lease, not a copied lease.
 * @param[in] lease Candidate lease.
 * @return Owned slot or null.
 */
static cnor_module_arena_pool_slot_t *
owned(const cnor_module_arena_pool_lease_t *lease)
{
    if (!lease || !valid(lease->pool) || lease->index >= lease->pool->count)
    {
        return CNOR_NULL;
    }
    cnor_module_arena_pool_slot_t *slot = &lease->pool->slots[lease->index];
    return slot->owner == lease ? slot : CNOR_NULL;
}

cnor_bool_t
cnor_module_arena_pool_init(cnor_module_arena_pool_t *pool, cnor_module_arena_pool_slot_t *slots,
                            cnor_size_t count)
{
    if (!pool || pool->self || !slots || !count || count > CNOR_SIZE_MAX / sizeof(*slots))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        cnor_module_arena_pool_slot_t *slot = &slots[i];
        cnor_uintptr_t base = (cnor_uintptr_t)slot->bytes;
        if (!base || !slot->capacity || slot->capacity > CNOR_UINTPTR_MAX - base ||
            !slot->backend || !slot->backend->protect || !slot->backend->sync ||
            (unsigned)slot->backend->policy > CNOR_MODULE_CODE_WX || slot->owner ||
            slot->arena.sealed)
        {
            return CNOR_FALSE;
        }
        for (cnor_size_t j = 0; j < i; ++j)
        {
            cnor_uintptr_t other = (cnor_uintptr_t)slots[j].bytes;
            if (base < other + slots[j].capacity && other < base + slot->capacity)
            {
                return CNOR_FALSE;
            }
        }
    }
    pool->slots = slots;
    pool->count = count;
    pool->self = pool;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_module_arena_pool_acquire(cnor_module_arena_pool_t *pool,
                               cnor_module_arena_pool_lease_t *lease, cnor_size_t size,
                               cnor_module_code_policy_t minimum)
{
    if (!valid(pool) || !lease || lease->pool || !size || (unsigned)minimum > CNOR_MODULE_CODE_WX)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < pool->count; ++i)
    {
        cnor_module_arena_pool_slot_t *slot = &pool->slots[i];
        if (!slot->owner && slot->capacity >= size && slot->backend->policy >= minimum)
        {
            if (!cnor_module_arena_init(&slot->arena, slot->bytes, slot->capacity, slot->backend,
                                        minimum))
            {
                return CNOR_FALSE;
            }
            lease->pool = pool;
            lease->index = i;
            slot->owner = lease;
            return CNOR_TRUE;
        }
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_module_arena_pool_stage(cnor_module_arena_pool_lease_t *lease, const cnor_uint8_t *bytes,
                             cnor_size_t size)
{
    cnor_module_arena_pool_slot_t *slot = owned(lease);
    return slot && cnor_module_arena_stage(&slot->arena, bytes, size);
}

const cnor_uint8_t *
cnor_module_arena_pool_address(const cnor_module_arena_pool_lease_t *lease)
{
    cnor_module_arena_pool_slot_t *slot = owned(lease);
    return slot && slot->arena.sealed ? slot->bytes : CNOR_NULL;
}

cnor_bool_t
cnor_module_arena_pool_release(cnor_module_arena_pool_lease_t *lease)
{
    cnor_module_arena_pool_slot_t *slot = owned(lease);
    if (!slot || (slot->arena.sealed && !cnor_module_arena_release(&slot->arena)))
    {
        return CNOR_FALSE;
    }
    slot->owner = CNOR_NULL;
    lease->pool = CNOR_NULL;
    lease->index = 0;
    return CNOR_TRUE;
}

cnor_size_t
cnor_module_arena_pool_used(const cnor_module_arena_pool_t *pool)
{
    cnor_size_t used = 0;
    if (valid(pool))
    {
        for (cnor_size_t i = 0; i < pool->count; ++i)
        {
            if (pool->slots[i].owner)
            {
                ++used;
            }
        }
    }
    return used;
}
