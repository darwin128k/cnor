/**
 * @file
 * @brief Code memory protection capabilities and replaceable permission transitions.
 */
#ifndef CNOR_MODULE_ARENA_BACKEND_H
#define CNOR_MODULE_ARENA_BACKEND_H

#include "cnor/types/boolean.h"

/**
 * @brief Minimum enforced protection for a reserved native code arena.
 */
enum cnor_module_code_policy
{
    /**
     * @brief No hardware protection, explicitly selected by a flat-memory caller.
     */
    CNOR_MODULE_CODE_FLAT = 0,
    /**
     * @brief Executable code is supervisor read-only after sealing, but writes may execute.
     */
    CNOR_MODULE_CODE_READ_ONLY,
    /**
     * @brief Hardware enforces writable/non-executable and executable/non-writable modes.
     */
    CNOR_MODULE_CODE_WX
};
/**
 * @brief Alias for one backend protection guarantee.
 */
typedef enum cnor_module_code_policy cnor_module_code_policy_t;

/**
 * @brief Transition an exclusive reserved arena between staging and executable states.
 * A false result leaves the previous mode unchanged.
 * At WX strength, writable mode must not execute and sealed mode must not write.
 * At READ_ONLY strength, sealed mode must not write through any live mapping.
 * @param[in,out] context Caller-owned native arena policy state.
 * @param[in] sealed True for executable sealed mode, false for writable staging mode.
 * @return true after the requested permission transition.
 */
typedef cnor_bool_t (*cnor_module_arena_protect_fn_t)(void *context, cnor_bool_t sealed);

/**
 * @brief Synchronize data writes and instruction visibility for this arena.
 * @param[in,out] context Caller-owned native arena policy state.
 */
typedef void (*cnor_module_arena_sync_fn_t)(void *context);

/**
 * @brief Stable protection backend for one exclusive caller-owned code region.
 */
struct cnor_module_arena_backend
{
    /**
     * @brief Truthful hardware guarantee; callers may require a minimum.
     */
    cnor_module_code_policy_t policy;
    /**
     * @brief Required atomic permission transition.
     */
    cnor_module_arena_protect_fn_t protect;
    /**
     * @brief Required instruction synchronization.
     */
    cnor_module_arena_sync_fn_t sync;
    /**
     * @brief Borrowed backend context.
     */
    void *context;
};
/**
 * @brief Alias for a code arena backend.
 */
typedef struct cnor_module_arena_backend cnor_module_arena_backend_t;

#endif /* CNOR_MODULE_ARENA_BACKEND_H */
