/**
 * @file
 * @brief Bounded exclusive code reservations and retry-safe release.
 */
#include "cnor/module/arena/pool.h"

/**
 * @brief Check stable pool identity.
 * @param[in] pool Candidate registry.
 * @return true when initialized at this address.
 */
static bool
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
        return NULL;
    }
    cnor_module_arena_pool_slot_t *slot = &lease->pool->slots[lease->index];
    return slot->owner == lease ? slot : NULL;
}

bool
cnor_module_arena_pool_init(cnor_module_arena_pool_t *pool, cnor_module_arena_pool_slot_t *slots,
                            size_t count)
{
    if (!pool || pool->self || !slots || !count || count > SIZE_MAX / sizeof(*slots))
    {
        return false;
    }
    for (size_t i = 0; i < count; ++i)
    {
        cnor_module_arena_pool_slot_t *slot = &slots[i];
        uintptr_t base = (uintptr_t)slot->bytes;
        if (!base || !slot->capacity || slot->capacity > UINTPTR_MAX - base || !slot->backend ||
            !slot->backend->protect || !slot->backend->sync ||
            (unsigned)slot->backend->policy > CNOR_MODULE_CODE_WX || slot->owner ||
            slot->arena.sealed)
        {
            return false;
        }
        for (size_t j = 0; j < i; ++j)
        {
            uintptr_t other = (uintptr_t)slots[j].bytes;
            if (base < other + slots[j].capacity && other < base + slot->capacity)
            {
                return false;
            }
        }
    }
    pool->slots = slots;
    pool->count = count;
    pool->self = pool;
    return true;
}

bool
cnor_module_arena_pool_acquire(cnor_module_arena_pool_t *pool,
                               cnor_module_arena_pool_lease_t *lease, size_t size,
                               cnor_module_code_policy_t minimum)
{
    if (!valid(pool) || !lease || lease->pool || !size || (unsigned)minimum > CNOR_MODULE_CODE_WX)
    {
        return false;
    }
    for (size_t i = 0; i < pool->count; ++i)
    {
        cnor_module_arena_pool_slot_t *slot = &pool->slots[i];
        if (!slot->owner && slot->capacity >= size && slot->backend->policy >= minimum)
        {
            if (!cnor_module_arena_init(&slot->arena, slot->bytes, slot->capacity, slot->backend,
                                        minimum))
            {
                return false;
            }
            lease->pool = pool;
            lease->index = i;
            slot->owner = lease;
            return true;
        }
    }
    return false;
}

bool
cnor_module_arena_pool_stage(cnor_module_arena_pool_lease_t *lease, const uint8_t *bytes,
                             size_t size)
{
    cnor_module_arena_pool_slot_t *slot = owned(lease);
    return slot && cnor_module_arena_stage(&slot->arena, bytes, size);
}

const uint8_t *
cnor_module_arena_pool_address(const cnor_module_arena_pool_lease_t *lease)
{
    cnor_module_arena_pool_slot_t *slot = owned(lease);
    return slot && slot->arena.sealed ? slot->bytes : NULL;
}

bool
cnor_module_arena_pool_release(cnor_module_arena_pool_lease_t *lease)
{
    cnor_module_arena_pool_slot_t *slot = owned(lease);
    if (!slot || (slot->arena.sealed && !cnor_module_arena_release(&slot->arena)))
    {
        return false;
    }
    slot->owner = NULL;
    lease->pool = NULL;
    lease->index = 0;
    return true;
}

size_t
cnor_module_arena_pool_used(const cnor_module_arena_pool_t *pool)
{
    size_t used = 0;
    if (valid(pool))
    {
        for (size_t i = 0; i < pool->count; ++i)
        {
            if (pool->slots[i].owner)
            {
                ++used;
            }
        }
    }
    return used;
}
