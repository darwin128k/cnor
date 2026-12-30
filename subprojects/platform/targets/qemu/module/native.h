/**
 * @file
 * @brief Independent native pages composed with the portable arena pool.
 */
#ifndef CNOR_QEMU_MODULE_NATIVE_H
#define CNOR_QEMU_MODULE_NATIVE_H

#include "cnor/module/image/backend.h"
#include "cnor/module/arena/pool.h"
#include "cnor/memory/virtual.h"
#include "targets/qemu/module/pages.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Native protection context for one exclusive mapped page.
 */
struct cnor_qemu_module_page
{
    /**
     * @brief Optional active exclusive identity space.
     */
    cnor_virtual_t *space;
    /**
     * @brief Exact identity address of this page.
     */
    cnor_uintptr_t base;
};
/**
 * @brief Alias for one native page.
 */
typedef struct cnor_qemu_module_page cnor_qemu_module_page_t;

/**
 * @brief Stable test-only composition of independent code pages.
 */
struct cnor_qemu_module_pool
{
    /**
     * @brief Portable exclusive reservation registry.
     */
    cnor_module_arena_pool_t pool;
    /**
     * @brief Configured independent pool slots.
     */
    cnor_module_arena_pool_slot_t slots[CNOR_QEMU_MODULE_PAGE_COUNT];
    /**
     * @brief Native permission backends.
     */
    cnor_module_arena_backend_t memory[CNOR_QEMU_MODULE_PAGE_COUNT];
    /**
     * @brief Per-page native protection state.
     */
    cnor_qemu_module_page_t pages[CNOR_QEMU_MODULE_PAGE_COUNT];
    /**
     * @brief Optional active space retained until release.
     */
    cnor_virtual_t *space;
};
/**
 * @brief Alias for the native page pool.
 */
typedef struct cnor_qemu_module_pool cnor_qemu_module_pool_t;

/**
 * @brief Caller-owned image backend; independent reservation taken on stage.
 */
struct cnor_qemu_module_native
{
    /**
     * @brief Stable shared pool composition.
     */
    cnor_qemu_module_pool_t *pool;
    /**
     * @brief Required protection guarantee.
     */
    cnor_module_code_policy_t minimum;
    /**
     * @brief Exact reservation while an image is prepared.
     */
    cnor_module_arena_pool_lease_t lease;
    /**
     * @brief True after a real rejected supervisor store.
     */
    volatile cnor_bool_t fault_seen;
};
/**
 * @brief Alias for an individual native image backend.
 */
typedef struct cnor_qemu_module_native cnor_qemu_module_native_t;

/**
 * @brief Bind two reserved independent pages to the portable pool.
 * @param[out] pool Fresh zero-initialized stable storage.
 * @param[in,out] space Active exclusive identity space, null for flat mode.
 * @return true for a supported native profile.
 */
cnor_bool_t
cnor_qemu_module_pool_init(cnor_qemu_module_pool_t *pool, cnor_virtual_t *space);

/**
 * @brief Initialize one image backend with explicit minimum protection.
 * @param[out] backend Caller-owned image backend descriptor.
 * @param[out] native Fresh zero-initialized image backend state.
 * @param[in,out] pool Live shared native pool.
 * @param[in] minimum Required policy; WX is rejected on legacy MMUs.
 * @return true when the native execution profile satisfies the minimum.
 */
cnor_bool_t
cnor_qemu_module_backend(cnor_module_image_backend_t *backend, cnor_qemu_module_native_t *native,
                         cnor_qemu_module_pool_t *pool, cnor_module_code_policy_t minimum);

/**
 * @brief Check that a callback resides inside this image's currently sealed page.
 * @param[in] native Initialized image backend with live lease.
 * @param[in] address Native callback address.
 * @return true if within that independent protected page.
 */
cnor_bool_t
cnor_qemu_module_contains(const cnor_qemu_module_native_t *native, cnor_uintptr_t address);

/**
 * @brief Verify all reservations are released before deactivating the native space.
 * Live code is fatal; the smoke stops instead of exposing it through a flat mapping.
 * @param[in] pool Initialized native pool.
 * @return true when all reserved bytes are cleared.
 */
cnor_bool_t
cnor_qemu_module_finish(const cnor_qemu_module_pool_t *pool);

#endif /* CNOR_QEMU_MODULE_NATIVE_H */
