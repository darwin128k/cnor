/**
 * @file
 * @brief Optional bounded code arena lifecycle independent of native image format.
 */
#ifndef CNOR_MODULE_ARENA_H
#define CNOR_MODULE_ARENA_H

#include "cnor/module/arena/backend.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Exclusive reserved code storage, accessed only through its owner.
 * The caller serializes native execution and permission changes.
 */
struct cnor_module_arena
{
    /**
     * @brief Exclusive addressable region, at the same address in both modes.
     */
    cnor_uint8_t *bytes;
    /**
     * @brief Complete reserved region in bytes.
     */
    cnor_size_t capacity;
    /**
     * @brief Borrowed backend kept alive through release.
     */
    const cnor_module_arena_backend_t *backend;
    /**
     * @brief True only while code is sealed and may be executed.
     */
    cnor_bool_t sealed;
};
/**
 * @brief Alias for one stable exclusive code arena.
 */
typedef struct cnor_module_arena cnor_module_arena_t;

/**
 * @brief Prepare a reserved region for staging, rejecting an insufficient policy.
 * @param[out] arena Zero-initialized or empty owner state; never copy while sealed.
 * @param[in,out] bytes Exclusive writable-addressable region, no live aliases.
 * @param[in] capacity Nonzero complete region size in bytes.
 * @param[in] backend Stable native protection backend.
 * @param[in] minimum Required guarantee, never silently downgraded.
 * @return true when the requested writable state is established.
 */
cnor_bool_t
cnor_module_arena_init(cnor_module_arena_t *arena, cnor_uint8_t *bytes, cnor_size_t capacity,
                       const cnor_module_arena_backend_t *backend,
                       cnor_module_code_policy_t minimum);

/**
 * @brief Copy disjoint image code, clear padding, synchronize and seal.
 * No executable callback may be published before this returns true.
 * @param[in,out] arena Initialized empty arena.
 * @param[in] bytes Readable disjoint source data.
 * @param[in] size Nonzero payload length in bytes.
 * @return true after sealing; failed seal leaves cleared writable storage.
 */
cnor_bool_t
cnor_module_arena_stage(cnor_module_arena_t *arena, const cnor_uint8_t *bytes, cnor_size_t size);

/**
 * @brief Revoke executable mode before clearing released code.
 * The caller has stopped all execution and released all callable references.
 * @param[in,out] arena Sealed arena.
 * @return true after wiping; a failed transition retains sealed ownership for retry.
 */
cnor_bool_t
cnor_module_arena_release(cnor_module_arena_t *arena);

#endif /* CNOR_MODULE_ARENA_H */
