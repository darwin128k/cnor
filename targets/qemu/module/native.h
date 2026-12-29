/**
 * @file
 * @brief Native module arena backend with explicit flat or MMU read-only policy.
 */
#ifndef CNOR_QEMU_MODULE_NATIVE_H
#define CNOR_QEMU_MODULE_NATIVE_H
#include "cnor/module/image/backend.h"
#include "cnor/module/arena.h"
#include "cnor/memory/virtual.h"

/**
 * @brief Caller-owned state for the exclusive native smoke code arena.
 */
struct cnor_qemu_module_native
{
    /**
     * @brief Optional active exclusive identity space; null for flat mode.
     */
    cnor_virtual_t *space;
    /**
     * @brief Native permission backend retained by the shared arena.
     */
    cnor_module_arena_backend_t memory;
    /**
     * @brief Portable reserved-code lifecycle.
     */
    cnor_module_arena_t arena;
    /**
     * @brief True after a real rejected supervisor write was observed.
     */
    volatile bool fault_seen;
};
/**
 * @brief Alias for the native smoke backend state.
 */
typedef struct cnor_qemu_module_native cnor_qemu_module_native_t;

/**
 * @brief Initialize the trusted native image backend with explicit minimum protection.
 * ARM also requires caches disabled; legacy native profiles do not support NX.
 * @param[out] backend Caller-owned image descriptor.
 * @param[out] native Fresh state with arena.sealed initialized to false.
 * @param[in,out] space Active exclusive identity space, null for flat addressing.
 * @param[in] minimum Required protection policy; WX is rejected on legacy MMUs.
 * @return true when the native execution profile satisfies the minimum.
 */
bool
cnor_qemu_module_backend(cnor_module_image_backend_t *backend, cnor_qemu_module_native_t *native,
                         cnor_virtual_t *space, cnor_module_code_policy_t minimum);

/**
 * @brief Check the entire native code arena is cleared after release.
 * @return true if no staged executable byte remains.
 */
bool
cnor_qemu_module_cleared(void);
/**
 * @brief Verify release before the caller can deactivate the protection space.
 * A sealed arena at the end of this smoke proof is a fatal invariant violation;
 * the test stops instead of exposing live code through a flat mapping.
 * @param[in] native Initialized native arena state.
 * @return true for a drained arena with the required native proof.
 */
bool
cnor_qemu_module_finish(const cnor_qemu_module_native_t *native);
#endif
