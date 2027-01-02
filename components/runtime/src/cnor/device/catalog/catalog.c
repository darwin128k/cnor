/**
 * @file
 * @brief Deterministic authenticated driver activation with retryable lifetime ownership.
 */
#include "cnor/device/catalog.h"
#include "cnor/dev.h"
#include "cnor/dev/binding.h"
#include "cnor/module/image/parse.h"
#include "cnor/module/image/signed.h"
#include "cnor/module/resolver.h"
#include "cnor/service.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

cnor_device_catalog_status_t
cnor_device_catalog_select(const cnor_dev_t *device, const cnor_device_catalog_entry_t *entries,
                           lh_usize_t count, const cnor_device_catalog_entry_t **selected)
{
    if (!selected || !cnor_dev_validate(device) || (count && !entries) ||
        count > LH_USIZE_T_MAX / sizeof(*entries))
    {
        return CNOR_CATALOG_INVALID;
    }
    lh_usize_t best = LH_USIZE_T_MAX;
    const cnor_device_catalog_entry_t *match = lh_null;
    lh_bool_t ambiguous = lh_bool_false;
    for (lh_usize_t i = 0; i < count; ++i)
    {
        const cnor_device_catalog_entry_t *entry = &entries[i];
        if (!entry->compatible || !entry->compatible[0] || !entry->locator || !entry->locator[0] ||
            !entry->module_id || !entry->algorithm || !entry->key)
        {
            return CNOR_CATALOG_INVALID;
        }
        lh_usize_t rank = cnor_dev_compatible_rank(device, entry->compatible);
        if (rank == LH_USIZE_T_MAX)
        {
            continue;
        }
        if (rank < best)
        {
            best = rank;
            match = entry;
            ambiguous = lh_bool_false;
        }
        else if (rank == best)
        {
            ambiguous = lh_bool_true;
        }
    }
    if (!match)
    {
        return CNOR_CATALOG_NO_MATCH;
    }
    if (ambiguous)
    {
        return CNOR_CATALOG_AMBIGUOUS;
    }
    *selected = match;
    return CNOR_CATALOG_OK;
}

/**
 * @brief Release owned resources in reverse acquisition order.
 * @param[in,out] instance Owned instance with its operation guard held.
 * @return Explicit outcome, preserving ownership on failure.
 */
static cnor_device_catalog_status_t
cleanup(cnor_device_catalog_binding_t *instance)
{
    if (cnor_dev_unbind(&instance->binding) != CNOR_DEV_BINDING_OK ||
        !cnor_service_release(&instance->lease))
    {
        return CNOR_CATALOG_CLEANUP_FAILED;
    }
    if (instance->resolver)
    {
        cnor_status_t status = cnor_module_resolver_unload(instance->resolver);
        if (status != CNOR_OK)
        {
            return status == CNOR_BUSY ? CNOR_CATALOG_BUSY : CNOR_CATALOG_CLEANUP_FAILED;
        }
        instance->resolver = lh_null;
    }
    if (instance->image.prepared)
    {
        cnor_status_t status = cnor_module_image_unload(&instance->image);
        if (status != CNOR_OK)
        {
            return status == CNOR_BUSY ? CNOR_CATALOG_BUSY : CNOR_CATALOG_CLEANUP_FAILED;
        }
    }
    instance->self = lh_null;
    return CNOR_CATALOG_OK;
}

/**
 * @brief Finish a failed activation and preserve pending cleanup if necessary.
 * @param[in,out] instance Owned instance with operation guard held.
 * @param[in] cause Original activation failure.
 * @return Original failure after cleanup, or pending cleanup status.
 */
static cnor_device_catalog_status_t
fail(cnor_device_catalog_binding_t *instance, cnor_device_catalog_status_t cause)
{
    cnor_device_catalog_status_t status = cleanup(instance);
    instance->busy = lh_bool_false;
    return status == CNOR_CATALOG_OK ? cause : status;
}

/**
 * @brief Require an exact driver capability in the trusted native plan.
 * @param[in] entry Selected catalog entry.
 * @return true for an exact valid driver export.
 */
static lh_bool_t
driver_plan(const cnor_device_catalog_entry_t *entry)
{
    if (!entry->bindings || !cnor_module_runtime_bindings_valid(entry->module_id, entry->bindings))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < entry->bindings->export_count; ++i)
    {
        const cnor_service_capability_t *capability = &entry->bindings->exports[i];
        if (capability->version == CNOR_DEVICE_DRIVER_VERSION &&
            lh_str_ptr_equals(capability->contract, CNOR_DEVICE_DRIVER_CONTRACT, lh_bool_false) &&
            capability->interface)
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Pin and bind the activated driver's exact capability.
 * @param[in,out] instance Owned catalog state.
 * @param[in,out] runtime Initialized runtime.
 * @param[in] device Trusted device.
 * @param[in] entry Selected entry.
 * @param[in,out] driver_context Trusted device state.
 * @return Explicit binding result, rolling back owned activation on failure.
 */
static cnor_device_catalog_status_t
bind_loaded(cnor_device_catalog_binding_t *instance, cnor_module_runtime_t *runtime,
            const cnor_dev_t *device, const cnor_device_catalog_entry_t *entry,
            void *driver_context)
{
    if (cnor_module_runtime_acquire_service(runtime, entry->module_id, CNOR_DEVICE_DRIVER_CONTRACT,
                                            CNOR_DEVICE_DRIVER_VERSION,
                                            &instance->lease) != CNOR_SERVICE_OK)
    {
        return fail(instance, CNOR_CATALOG_BIND_FAILED);
    }
    const cnor_dev_driver_t *driver = cnor_service_interface(&instance->lease);
    if (!driver ||
        cnor_dev_compatible_rank(device, driver->compatible) !=
            cnor_dev_compatible_rank(device, entry->compatible) ||
        cnor_dev_bind(&instance->binding, device, &driver, 1, driver_context) !=
            CNOR_DEV_BINDING_OK)
    {
        return fail(instance, CNOR_CATALOG_BIND_FAILED);
    }
    instance->busy = lh_bool_false;
    return CNOR_CATALOG_OK;
}

cnor_device_catalog_status_t
cnor_device_catalog_attach(cnor_device_catalog_binding_t *instance, cnor_module_runtime_t *runtime,
                           const cnor_dev_t *device, const cnor_device_catalog_entry_t *entries,
                           lh_usize_t count, const cnor_device_catalog_source_t *source,
                           lh_u8_t *scratch, lh_usize_t capacity,
                           const cnor_module_verifier_t *verifier, void *driver_context)
{
    if (!instance || !runtime || !source || !source->read || !scratch || !capacity || !verifier ||
        !verifier->verify || (instance->self && instance->self != instance))
    {
        return CNOR_CATALOG_INVALID;
    }
    if (runtime->busy || instance->self || instance->busy || instance->image.prepared ||
        lh_ref_set_ref_get_owner(&instance->lease.reference) || instance->binding.driver)
    {
        return CNOR_CATALOG_BUSY;
    }
    const cnor_device_catalog_entry_t *entry;
    cnor_device_catalog_status_t status =
        cnor_device_catalog_select(device, entries, count, &entry);
    if (status != CNOR_CATALOG_OK)
    {
        return status;
    }
    const cnor_module_image_backend_t *backend = entry->backend;
    if (!backend || !backend->stage || !backend->release || !entry->bindings)
    {
        return CNOR_CATALOG_INVALID;
    }
    instance->self = instance;
    instance->busy = lh_bool_true;
    if (cnor_module_runtime_acquire(runtime, entry->module_id, &instance->lease))
    {
        return fail(instance, CNOR_CATALOG_BUSY);
    }
    lh_usize_t size = 0;
    if (!cnor_load_source_read(source, entry->locator, scratch, capacity, &size))
    {
        return fail(instance, CNOR_CATALOG_SOURCE_FAILED);
    }
    cnor_module_signed_view_t signed_view;
    cnor_module_image_view_t view;
    if (cnor_module_image_authenticate(scratch, size, verifier, &signed_view) != CNOR_OK ||
        signed_view.algorithm != entry->algorithm || signed_view.key != entry->key ||
        !cnor_module_image_parse(signed_view.bytes, signed_view.size, backend->machine,
                                 backend->alignment, &view) ||
        view.id != entry->module_id || view.stop == CNOR_MODULE_IMAGE_NO_STOP)
    {
        return fail(instance, CNOR_CATALOG_AUTH_FAILED);
    }
    if (!cnor_module_image_matches(&view, entry->bindings))
    {
        return fail(instance, CNOR_CATALOG_BIND_FAILED);
    }
    if (!driver_plan(entry))
    {
        return fail(instance, CNOR_CATALOG_BIND_FAILED);
    }
    if (cnor_module_image_load_bound(&instance->image, runtime, signed_view.bytes, signed_view.size,
                                     backend, entry->module_context, entry->bindings) != CNOR_OK)
    {
        return fail(instance, CNOR_CATALOG_LOAD_FAILED);
    }
    return bind_loaded(instance, runtime, device, entry, driver_context);
}

cnor_device_catalog_status_t
cnor_device_catalog_attach_resolved(cnor_device_catalog_binding_t *instance,
                                    cnor_module_runtime_t *runtime, const cnor_dev_t *device,
                                    const cnor_device_catalog_entry_t *entries, lh_usize_t count,
                                    cnor_module_resolver_t *resolver,
                                    cnor_module_resolver_slot_t *slots, lh_usize_t slot_count,
                                    const cnor_module_resolver_spec_t *specs, lh_usize_t spec_count,
                                    const cnor_device_catalog_source_t *source, lh_u8_t *scratch,
                                    lh_usize_t capacity, const cnor_module_verifier_t *verifier,
                                    void *driver_context)
{
    if (!instance || !runtime || !resolver || !slots || !slot_count || !specs || !spec_count ||
        spec_count > LH_USIZE_T_MAX / sizeof(*specs) || !source || !source->read || !scratch ||
        !capacity || !verifier || !verifier->verify ||
        (instance->self && instance->self != instance))
    {
        return CNOR_CATALOG_INVALID;
    }
    if (instance->self || instance->busy || instance->image.prepared ||
        lh_ref_set_ref_get_owner(&instance->lease.reference) || instance->binding.driver ||
        instance->resolver || resolver->self || resolver->busy || runtime->busy)
    {
        return CNOR_CATALOG_BUSY;
    }
    const cnor_device_catalog_entry_t *entry;
    cnor_device_catalog_status_t selected =
        cnor_device_catalog_select(device, entries, count, &entry);
    if (selected != CNOR_CATALOG_OK)
    {
        return selected;
    }
    const cnor_module_resolver_spec_t *root = lh_null;
    for (lh_usize_t i = 0; i < spec_count; ++i)
    {
        if (specs[i].id == entry->module_id)
        {
            if (root)
            {
                return CNOR_CATALOG_INVALID;
            }
            root = &specs[i];
        }
    }
    if (!root || root->builtin || root->algorithm != entry->algorithm || root->key != entry->key ||
        !lh_str_ptr_equals(root->locator, entry->locator, lh_bool_false) ||
        root->backend != entry->backend || root->context != entry->module_context ||
        root->bindings != entry->bindings || !driver_plan(entry))
    {
        return CNOR_CATALOG_INVALID;
    }
    instance->self = instance;
    instance->busy = lh_bool_true;
    instance->resolver = resolver;
    cnor_status_t status =
        cnor_module_resolver_load(resolver, runtime, slots, slot_count, specs, spec_count,
                                  entry->module_id, source, scratch, capacity, verifier);
    if (status != CNOR_OK)
    {
        return fail(instance, status == CNOR_AUTH_FAILED ? CNOR_CATALOG_AUTH_FAILED
                              : status == CNOR_BUSY      ? CNOR_CATALOG_BUSY
                                                         : CNOR_CATALOG_LOAD_FAILED);
    }
    return bind_loaded(instance, runtime, device, entry, driver_context);
}

cnor_device_catalog_status_t
cnor_device_catalog_detach(cnor_device_catalog_binding_t *instance)
{
    if (!instance || (instance->self && instance->self != instance))
    {
        return CNOR_CATALOG_INVALID;
    }
    if (instance->busy)
    {
        return CNOR_CATALOG_BUSY;
    }
    if (!instance->self)
    {
        return CNOR_CATALOG_OK;
    }
    instance->busy = lh_bool_true;
    cnor_device_catalog_status_t status = cleanup(instance);
    instance->busy = lh_bool_false;
    return status;
}
