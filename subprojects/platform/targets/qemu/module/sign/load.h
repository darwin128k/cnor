/**
 * @file
 * @brief Native signed-module smoke proof over a real module file.
 */
#ifndef CNOR_QEMU_MODULE_SIGN_LOAD_H
#define CNOR_QEMU_MODULE_SIGN_LOAD_H

#include "cnor/device/catalog/file.h"
#include "cnor/device/catalog.h"
#include "targets/qemu/module/fixture.h"
#include "targets/qemu/module/provider/fixture.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Reject tampered and unsigned images, then load the genuine signed file.
 * @param[in,out] catalog Stable detached catalog state.
 * @param[in,out] runtime Initialized module namespace.
 * @param[in,out] vfs Live source namespace.
 * @param[in] path Trusted module path.
 * @param[out] scratch Exclusive image buffer.
 * @param[in] capacity Buffer size.
 * @param[in] backend Trusted native executable backend.
 * @param[in,out] context Trusted native callback context.
 * @param[in,out] bindings Trusted binding plan.
 * @param[in] provider_path Independent signed provider file.
 * @param[in] provider_backend Independent native protection backend.
 * @param[in,out] provider Trusted native provider context.
 * @param[in,out] base_bindings Exact prerequisite export plan.
 * @return true only after authentication rejection tests and successful genuine load.
 */
cnor_bool_t
cnor_qemu_module_signed_load(cnor_device_catalog_binding_t *catalog, cnor_module_runtime_t *runtime,
                             cnor_vfs_t *vfs, const char *path, cnor_uint8_t *scratch,
                             cnor_size_t capacity, const cnor_module_image_backend_t *backend,
                             cnor_qemu_module_fixture_t *context,
                             const cnor_module_bindings_t *bindings, const char *provider_path,
                             const cnor_module_image_backend_t *provider_backend,
                             cnor_qemu_module_provider_t *provider,
                             const cnor_module_bindings_t *base_bindings);

#endif /* CNOR_QEMU_MODULE_SIGN_LOAD_H */
