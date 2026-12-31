/**
 * @file
 * @brief Bounded exclusive code reservations and retry-safe release.
 */
#include "cnor/module/arena/pool.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/addr.h"
#include "lh/core/addr/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Check stable pool identity.
 * @param[in] pool Candidate registry.
 * @return true when initialized at this address.
 */
static lh_bool_t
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
        return lh_null;
    }
    cnor_module_arena_pool_slot_t *slot = &lease->pool->slots[lease->index];
    return slot->owner == lease ? slot : lh_null;
}

lh_bool_t
cnor_module_arena_pool_init(cnor_module_arena_pool_t *pool, cnor_module_arena_pool_slot_t *slots,
                            lh_usize_t count)
{
    if (!pool || pool->self || !slots || !count || count > LH_USIZE_T_MAX / sizeof(*slots))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        cnor_module_arena_pool_slot_t *slot = &slots[i];
        lh_uaddr_t base = (lh_uaddr_t)slot->bytes;
        if (!base || !slot->capacity || slot->capacity > LH_UADDR_T_MAX - base || !slot->backend ||
            !slot->backend->protect || !slot->backend->sync ||
            (unsigned)slot->backend->policy > CNOR_MODULE_CODE_WX || slot->owner ||
            slot->arena.sealed)
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            lh_uaddr_t other = (lh_uaddr_t)slots[j].bytes;
            if (base < other + slots[j].capacity && other < base + slot->capacity)
            {
                return lh_bool_false;
            }
        }
    }
    pool->slots = slots;
    pool->count = count;
    pool->self = pool;
    return lh_bool_true;
}

lh_bool_t
cnor_module_arena_pool_acquire(cnor_module_arena_pool_t *pool,
                               cnor_module_arena_pool_lease_t *lease, lh_usize_t size,
                               cnor_module_code_policy_t minimum)
{
    if (!valid(pool) || !lease || lease->pool || !size || (unsigned)minimum > CNOR_MODULE_CODE_WX)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < pool->count; ++i)
    {
        cnor_module_arena_pool_slot_t *slot = &pool->slots[i];
        if (!slot->owner && slot->capacity >= size && slot->backend->policy >= minimum)
        {
            if (!cnor_module_arena_init(&slot->arena, slot->bytes, slot->capacity, slot->backend,
                                        minimum))
            {
                return lh_bool_false;
            }
            lease->pool = pool;
            lease->index = i;
            slot->owner = lease;
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

lh_bool_t
cnor_module_arena_pool_stage(cnor_module_arena_pool_lease_t *lease, const lh_u8_t *bytes,
                             lh_usize_t size)
{
    cnor_module_arena_pool_slot_t *slot = owned(lease);
    return slot && cnor_module_arena_stage(&slot->arena, bytes, size);
}

const lh_u8_t *
cnor_module_arena_pool_address(const cnor_module_arena_pool_lease_t *lease)
{
    cnor_module_arena_pool_slot_t *slot = owned(lease);
    return slot && slot->arena.sealed ? slot->bytes : lh_null;
}

lh_bool_t
cnor_module_arena_pool_release(cnor_module_arena_pool_lease_t *lease)
{
    cnor_module_arena_pool_slot_t *slot = owned(lease);
    if (!slot || (slot->arena.sealed && !cnor_module_arena_release(&slot->arena)))
    {
        return lh_bool_false;
    }
    slot->owner = lh_null;
    lease->pool = lh_null;
    lease->index = 0;
    return lh_bool_true;
}

lh_usize_t
cnor_module_arena_pool_used(const cnor_module_arena_pool_t *pool)
{
    lh_usize_t used = 0;
    if (valid(pool))
    {
        for (lh_usize_t i = 0; i < pool->count; ++i)
        {
            if (pool->slots[i].owner)
            {
                ++used;
            }
        }
    }
    return used;
}
