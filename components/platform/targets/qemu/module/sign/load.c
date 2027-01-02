/**
 * @file
 * @brief Verify real independently signed native module bytes and deliberate modifications.
 */
#include "cnor/service.h"
#include "targets/qemu/module/sign/load.h"
#include "targets/qemu/module/sign/fixture.h"
#include "adapters/crypto/ed25519/ed25519.h"
#include "cnor/sys/module/image/file/read.h"
#include "cnor/module/image/signed.h"
#include "cnor/device/catalog.h"
#include "module-public.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Reject one modified envelope byte and restore the caller buffer.
 * @param[in,out] image Detached loaded module state.
 * @param[in,out] runtime Initialized module namespace.
 * @param[in,out] bytes Complete authentic envelope buffer.
 * @param[in] size Envelope length.
 * @param[in] offset Byte offset to alter.
 * @param[in] backend Trusted executable backend.
 * @param[in,out] context Trusted module callback context.
 * @param[in,out] bindings Trusted binding plan.
 * @param[in] verifier Real verification policy.
 * @return true when rejected without staging.
 */
static lh_bool_t
reject_mutation(cnor_module_image_t *image, cnor_module_runtime_t *runtime, lh_u8_t *bytes,
                lh_usize_t size, lh_usize_t offset, const cnor_module_image_backend_t *backend,
                void *context, const cnor_module_bindings_t *bindings,
                const cnor_module_verifier_t *verifier)
{
    bytes[offset] ^= 1u;
    cnor_status_t status = cnor_module_image_load_signed(image, runtime, bytes, size, backend,
                                                         context, bindings, verifier);
    bytes[offset] ^= 1u;
    return status == CNOR_AUTH_FAILED && !image->prepared && !image->entry.owner;
}

lh_bool_t
cnor_qemu_module_signed_load(cnor_device_catalog_binding_t *catalog, cnor_module_runtime_t *runtime,
                             cnor_fs_vfs_t *vfs, const char *path, lh_u8_t *scratch,
                             lh_usize_t capacity, const cnor_module_image_backend_t *backend,
                             cnor_qemu_module_fixture_t *context,
                             const cnor_module_bindings_t *bindings, const char *provider_path,
                             const cnor_module_image_backend_t *provider_backend,
                             cnor_qemu_module_provider_t *provider,
                             const cnor_module_bindings_t *base_bindings)
{
    cnor_ed25519_key_t key = {CNOR_QEMU_SIGNED_KEY_ID, CNOR_QEMU_SIGNED_PUBLIC_BYTES};
    cnor_ed25519_trust_t trust;
    cnor_module_verifier_t verifier;
    static cnor_sys_dev_catalog_file_t source;
    source.vfs = vfs;
    cnor_module_image_t *image = &catalog->image;
    lh_usize_t size;
    if (!cnor_ed25519_init(&verifier, &trust, &key, 1) ||
        !cnor_sys_dev_catalog_file_read(&source, path, scratch, capacity, &size) ||
        size <= CNOR_MODULE_SIGNED_HEADER_BYTES + CNOR_MODULE_ED25519_SIGNATURE_BYTES)
    {
        return lh_bool_false;
    }
    lh_usize_t payload_end = size - CNOR_MODULE_ED25519_SIGNATURE_BYTES;
    lh_usize_t image_size = payload_end - CNOR_MODULE_SIGNED_HEADER_BYTES;
    if (cnor_module_image_load_signed(image, runtime, scratch + CNOR_MODULE_SIGNED_HEADER_BYTES,
                                      image_size, backend, context, bindings,
                                      &verifier) != CNOR_AUTH_FAILED ||
        !reject_mutation(image, runtime, scratch, size, CNOR_MODULE_SIGNED_KEY_OFFSET, backend,
                         context, bindings, &verifier) ||
        !reject_mutation(image, runtime, scratch, size, payload_end - 1u, backend, context,
                         bindings, &verifier) ||
        !reject_mutation(image, runtime, scratch, size, size - 1u, backend, context, bindings,
                         &verifier))
    {
        return lh_bool_false;
    }
    /* Independently authenticate the service provider before using the dependency graph. */
    if (!cnor_sys_dev_catalog_file_read(&source, provider_path, scratch, capacity, &size) ||
        size <= CNOR_MODULE_SIGNED_HEADER_BYTES + CNOR_MODULE_ED25519_SIGNATURE_BYTES ||
        !reject_mutation(image, runtime, scratch, size, size - 1u, provider_backend, provider,
                         base_bindings, &verifier) ||
        provider->starts)
    {
        return lh_bool_false;
    }
    static const char *compatible[] = {CNOR_QEMU_MODULE_COMPATIBLE};
    static const cnor_dev_t device = {1, compatible, 1, lh_null, 0};
    cnor_device_catalog_entry_t entry = {CNOR_QEMU_MODULE_COMPATIBLE,
                                         path,
                                         CNOR_QEMU_MODULE_DYNAMIC_ID,
                                         CNOR_MODULE_SIGNED_ED25519,
                                         CNOR_QEMU_SIGNED_KEY_ID,
                                         backend,
                                         context,
                                         bindings};
    cnor_device_catalog_source_t reader = {cnor_sys_dev_catalog_file_read, &source};
    /* The complete signature is valid, but the selected policy must also match. */
    ++entry.key;
    if (cnor_device_catalog_attach(catalog, runtime, &device, &entry, 1, &reader, scratch, capacity,
                                   &verifier, context) != CNOR_CATALOG_AUTH_FAILED ||
        image->prepared)
    {
        return lh_bool_false;
    }
    --entry.key;
    ++entry.module_id;
    if (cnor_device_catalog_attach(catalog, runtime, &device, &entry, 1, &reader, scratch, capacity,
                                   &verifier, context) != CNOR_CATALOG_AUTH_FAILED ||
        image->prepared || context->starts)
    {
        return lh_bool_false;
    }
    --entry.module_id;
    static cnor_module_resolver_t resolver;
    static cnor_module_resolver_slot_t graph_slots[2];
    cnor_module_resolver_spec_t specs[] = {{CNOR_QEMU_MODULE_BASE_ID, lh_null, 0, base_bindings,
                                            lh_null, provider_path, entry.algorithm, entry.key,
                                            provider_backend, provider},
                                           {entry.module_id, lh_null, 0, bindings, lh_null, path,
                                            entry.algorithm, entry.key, backend, context}};
    /* An authenticated root cannot add a plain dependency absent from its trusted image. */
    lh_u32_t unexpected = CNOR_QEMU_MODULE_BASE_ID;
    specs[1].
        requires
    = &unexpected;
    specs[1].requires_count = 1;
    if (cnor_device_catalog_attach_resolved(
            catalog, runtime, &device, &entry, 1, &resolver, graph_slots,
            sizeof(graph_slots) / sizeof(graph_slots[0]), specs, sizeof(specs) / sizeof(specs[0]),
            &reader, scratch, capacity, &verifier, context) != CNOR_CATALOG_AUTH_FAILED ||
        runtime->registry.count || cnor_service_ref_count(&runtime->registry, 0) || resolver.self ||
        context->starts || provider->active || provider->input.read || provider->starts != 1u ||
        provider->stops != 1u)
    {
        return lh_bool_false;
    }
    specs[1].
        requires
    = lh_null;
    specs[1].requires_count = 0;
    return cnor_device_catalog_attach_resolved(catalog, runtime, &device, &entry, 1, &resolver,
                                               graph_slots,
                                               sizeof(graph_slots) / sizeof(graph_slots[0]), specs,
                                               sizeof(specs) / sizeof(specs[0]), &reader, scratch,
                                               capacity, &verifier, context) == CNOR_CATALOG_OK;
}
