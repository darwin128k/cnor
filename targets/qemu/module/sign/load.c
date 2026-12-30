/**
 * @file
 * @brief Verify real independently signed native module bytes and deliberate modifications.
 */
#include "targets/qemu/module/sign/load.h"
#include "targets/qemu/module/sign/fixture.h"
#include "adapters/crypto/ed25519/ed25519.h"
#include "cnor/module/image/file/read.h"
#include "cnor/module/image/signed.h"
#include "cnor/device/catalog.h"
#include "module-public.h"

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
static bool
reject_mutation(cnor_module_image_t *image, cnor_module_runtime_t *runtime, uint8_t *bytes,
                size_t size, size_t offset, const cnor_module_image_backend_t *backend,
                void *context, const cnor_module_bindings_t *bindings,
                const cnor_module_verifier_t *verifier)
{
    bytes[offset] ^= 1u;
    cnor_status_t status = cnor_module_image_load_signed(image, runtime, bytes, size, backend,
                                                         context, bindings, verifier);
    bytes[offset] ^= 1u;
    return status == CNOR_AUTH_FAILED && !image->prepared && !image->entry.owner;
}

bool
cnor_qemu_module_signed_load(cnor_device_catalog_binding_t *catalog, cnor_module_runtime_t *runtime,
                             cnor_vfs_t *vfs, const char *path, uint8_t *scratch, size_t capacity,
                             const cnor_module_image_backend_t *backend,
                             cnor_qemu_module_fixture_t *context,
                             const cnor_module_bindings_t *bindings)
{
    cnor_ed25519_key_t key = {CNOR_QEMU_SIGNED_KEY_ID, CNOR_QEMU_SIGNED_PUBLIC_BYTES};
    cnor_ed25519_trust_t trust;
    cnor_module_verifier_t verifier;
    static cnor_device_catalog_file_t source;
    source.vfs = vfs;
    cnor_module_image_t *image = &catalog->image;
    size_t size;
    if (!cnor_ed25519_init(&verifier, &trust, &key, 1) ||
        !cnor_device_catalog_file_read(&source, path, scratch, capacity, &size) ||
        size <= CNOR_MODULE_SIGNED_HEADER_BYTES + CNOR_MODULE_ED25519_SIGNATURE_BYTES)
    {
        return false;
    }
    size_t payload_end = size - CNOR_MODULE_ED25519_SIGNATURE_BYTES;
    size_t image_size = payload_end - CNOR_MODULE_SIGNED_HEADER_BYTES;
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
        return false;
    }
    static const char *compatible[] = {CNOR_QEMU_MODULE_COMPATIBLE};
    static const cnor_device_t device = {1, compatible, 1, NULL, 0};
    cnor_device_catalog_entry_t entry = {CNOR_QEMU_MODULE_COMPATIBLE,
                                         path,
                                         CNOR_QEMU_MODULE_DYNAMIC_ID,
                                         CNOR_MODULE_SIGNED_ED25519,
                                         CNOR_QEMU_SIGNED_KEY_ID,
                                         backend,
                                         context,
                                         bindings};
    cnor_device_catalog_source_t reader = {cnor_device_catalog_file_read, &source};
    /* The complete signature is valid, but the selected policy must also match. */
    ++entry.key;
    if (cnor_device_catalog_attach(catalog, runtime, &device, &entry, 1, &reader, scratch, capacity,
                                   &verifier, context) != CNOR_CATALOG_AUTH_FAILED ||
        image->prepared)
    {
        return false;
    }
    --entry.key;
    ++entry.module_id;
    if (cnor_device_catalog_attach(catalog, runtime, &device, &entry, 1, &reader, scratch, capacity,
                                   &verifier, context) != CNOR_CATALOG_AUTH_FAILED ||
        image->prepared || context->starts)
    {
        return false;
    }
    --entry.module_id;
    return cnor_device_catalog_attach(catalog, runtime, &device, &entry, 1, &reader, scratch,
                                      capacity, &verifier, context) == CNOR_CATALOG_OK;
}
