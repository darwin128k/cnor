/**
 * @file
 * @brief Load a trusted native module image into the ordinary lifecycle contract.
 */
#ifndef CNOR_MODULE_IMAGE_H
#define CNOR_MODULE_IMAGE_H

#include "cnor/module/image/backend.h"
#include "cnor/module/image/format.h"
#include "cnor/module/runtime.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Stable caller-owned loaded module; do not copy, move or reinitialize while prepared.
 * No source file buffer is retained.
 * Callers serialize access. A backend or lifecycle callback cannot reenter
 * loading or unloading of this same image.
 */
struct cnor_module_image
{
    /**
     * @brief True after successful staging, until the backend releases code.
     */
    lh_bool_t prepared;
    /**
     * @brief Identity of this stable prepared storage, preventing copied releases.
     */
    struct cnor_module_image *self;
    /**
     * @brief Borrowed exclusive native staging backend while prepared.
     */
    const cnor_module_image_backend_t *backend;
    /**
     * @brief Ordinary lifecycle descriptor, same as a built-in module.
     */
    cnor_module_t module;
    /**
     * @brief Decoded stable dependency storage.
     */
    lh_u32_t
        requires[
            CNOR_MODULE_IMAGE_MAX_REQUIRES];
    /**
     * @brief Stable active runtime entry, if attached.
     */
    cnor_module_runtime_entry_t entry;
    /**
     * @brief A load or unload transaction is executing; reject reentry.
     */
    lh_bool_t busy;
};
/**
 * @brief Alias for a dynamically staged module instance.
 */
typedef struct cnor_module_image cnor_module_image_t;

/**
 * @brief Validate and stage a trusted image, then activate its ordinary module contract.
 * This is a privileged native-code loader, not a sandbox or signature verifier.
 * @param[in,out] image Stable zero-initialized or fully released state.
 * @param[in,out] runtime Initialized module namespace.
 * @param[in] bytes Borrowed image bytes, not retained beyond this call.
 * @param[in] size Image length in bytes.
 * @param[in] backend Stable exclusive native code backend.
 * @param[in,out] context Trusted module callback context kept live through shutdown.
 * @return Explicit lifecycle status; CNOR_BUSY for a reentrant operation;
 * CNOR_RELEASE_FAILED retains staged ownership for retry.
 */
cnor_status_t
cnor_module_image_load(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                       const lh_u8_t *bytes, lh_usize_t size,
                       const cnor_module_image_backend_t *backend, void *context);

/**
 * @brief Load a version-two image whose declarations match the native binding plan.
 * The plan is trusted caller-owned ABI storage, never read as pointers from disk.
 * @param[in,out] image Stable released image instance.
 * @param[in,out] runtime Initialized namespace.
 * @param[in] bytes Readable complete image, borrowed for this call.
 * @param[in] size Image length in bytes.
 * @param[in] backend Stable exclusive native code backend.
 * @param[in,out] context Trusted callback context, live through shutdown.
 * @param[in,out] bindings Stable binding plan or null for version one.
 * @return Explicit load or lifecycle status.
 */
cnor_status_t
cnor_module_image_load_bound(cnor_module_image_t *image, cnor_module_runtime_t *runtime,
                             const lh_u8_t *bytes, lh_usize_t size,
                             const cnor_module_image_backend_t *backend, void *context,
                             const cnor_module_bindings_t *bindings);

/**
 * @brief Stop only an unreferenced module and release its staged code.
 * This applies to tracked dependencies and leases. Privileged modules and
 * resident managers must drain untracked work before permitting release.
 * @param[in,out] image Stable prepared module, active or pending release.
 * @return CNOR_BUSY during a transaction or while dependents or leases exist;
 * release failure can be retried.
 */
cnor_status_t
cnor_module_image_unload(cnor_module_image_t *image);

#endif /* CNOR_MODULE_IMAGE_H */
