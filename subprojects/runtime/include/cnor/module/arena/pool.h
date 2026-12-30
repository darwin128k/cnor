/**
 * @file
 * @brief Optional bounded pool of independently protected executable regions.
 */
#ifndef CNOR_MODULE_ARENA_POOL_H
#define CNOR_MODULE_ARENA_POOL_H

#include "cnor/module/arena/pool/slot.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Caller-owned stable reservation registry.
 * The caller serializes access, execution and protection changes.
 * Backend callbacks must not reenter this pool.
 */
struct cnor_module_arena_pool
{
    /**
     * @brief Exact identity, null before initialization.
     */
    struct cnor_module_arena_pool *self;
    /**
     * @brief Borrowed exclusive slot array retained for the pool lifetime.
     */
    cnor_module_arena_pool_slot_t *slots;
    /**
     * @brief Number of configured slots.
     */
    cnor_size_t count;
};
/**
 * @brief Alias for the optional reservation registry.
 */
typedef struct cnor_module_arena_pool cnor_module_arena_pool_t;

/**
 * @brief Validate disjoint reserved regions without changing native permissions.
 * @param[out] pool Fresh zero-initialized stable storage.
 * @param[in,out] slots Configured exclusive regions with zero-initialized ownership.
 * @param[in] count Nonzero slot count.
 * @return true for a valid immutable region configuration.
 *
 * The caller guarantees that metadata, backends and source buffers are outside
 * the regions, that physical aliases cannot defeat isolation, and that each
 * backend controls only its own region. No heap is required.
 */
cnor_bool_t
cnor_module_arena_pool_init(cnor_module_arena_pool_t *pool, cnor_module_arena_pool_slot_t *slots,
                            cnor_size_t count);

/**
 * @brief Reserve the first free region satisfying payload size and minimum protection.
 * @param[in,out] pool Initialized stable pool.
 * @param[in,out] lease Stable unused lease, initially zero.
 * @param[in] size Nonzero required payload bytes.
 * @param[in] minimum Minimum protection guarantee.
 * @return true after writable initialization and clearing; failure leaves the lease unused.
 *
 * A failed native permission transition is not retried on a weaker region.
 */
cnor_bool_t
cnor_module_arena_pool_acquire(cnor_module_arena_pool_t *pool,
                               cnor_module_arena_pool_lease_t *lease, cnor_size_t size,
                               cnor_module_code_policy_t minimum);

/**
 * @brief Stage code in the reserved region, then seal it.
 * @param[in,out] lease Exact active reservation.
 * @param[in] bytes Readable source disjoint from the reserved region.
 * @param[in] size Payload bytes.
 * @return true only after successful sealing.
 */
cnor_bool_t
cnor_module_arena_pool_stage(cnor_module_arena_pool_lease_t *lease, const cnor_uint8_t *bytes,
                             cnor_size_t size);

/**
 * @brief Obtain the base of sealed code for native callback resolution.
 * @param[in] lease Exact active reservation.
 * @return Borrowed sealed code address, or null if not sealed.
 *
 * Never write through the returned pointer. It expires on successful release.
 */
const cnor_uint8_t *
cnor_module_arena_pool_address(const cnor_module_arena_pool_lease_t *lease);

/**
 * @brief Clear and return a reserved region; caller has quiesced all execution.
 * @param[in,out] lease Exact active reservation, invalidated on success.
 * @return true after release; a failed unseal retains the reservation for retry.
 *
 * An acquired but unsealed region is already cleared by the arena contract.
 * No other lease can obtain this region while the release is pending.
 */
cnor_bool_t
cnor_module_arena_pool_release(cnor_module_arena_pool_lease_t *lease);

/**
 * @brief Count occupied slots without depending on the native backend.
 * @param[in] pool Initialized pool.
 * @return Number of current reservations, zero for an invalid pool.
 */
cnor_size_t
cnor_module_arena_pool_used(const cnor_module_arena_pool_t *pool);

#endif /* CNOR_MODULE_ARENA_POOL_H */
