/**
 * @file
 * @brief Flat native native module proof backend.
 */
#ifndef CNOR_QEMU_MODULE_NATIVE_H
#define CNOR_QEMU_MODULE_NATIVE_H
#include "cnor/module/image/backend.h"

/**
 * @brief Caller-owned state for the exclusive native smoke code arena.
 */
struct cnor_qemu_module_native
{
    /**
     * @brief True while the arena holds staged executable bytes.
     */
    bool occupied;
};
/**
 * @brief Alias for the native smoke backend state.
 */
typedef struct cnor_qemu_module_native cnor_qemu_module_native_t;

/**
 * @brief Initialize the trusted native image backend.
 * Only the flat smoke environment is supported; ARM also requires D-cache disabled.
 * @param[out] backend Caller-owned descriptor.
 * @param[out] native Fresh exclusive arena ownership state.
 * @return true when the native execution profile is supported.
 */
bool
cnor_qemu_module_backend(cnor_module_image_backend_t *backend, cnor_qemu_module_native_t *native);

/**
 * @brief Check the entire native code arena is cleared after release.
 * @return true if no staged executable byte remains.
 */
bool
cnor_qemu_module_cleared(void);
#endif
