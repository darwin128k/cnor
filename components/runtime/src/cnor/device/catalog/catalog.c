/**
 * @file
 * @brief Deterministic authenticated driver activation with retryable lifetime ownership.
 */
#include "cnor/device/catalog.h"
#include "cnor/device.h"
#include "cnor/device/binding.h"
#include "cnor/module/image/parse.h"
#include "cnor/module/image/signed.h"
#include "cnor/module/resolver.h"
#include "cnor/service.h"
#include "lh/text.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

cnor_device_catalog_status_t
cnor_device_catalog_select(const cnor_device_t *device, const cnor_device_catalog_entry_t *entries,
                           lh_size_t count, const cnor_device_catalog_entry_t **selected)
{
    if (!selected || !cnor_device_validate(device) || (count && !entries) ||
        count > LH_SIZE_MAX / sizeof(*entries))
    {
        return CNOR_CATALOG_INVALID;
    }
    lh_size_t best = LH_SIZE_MAX;
    const cnor_device_catalog_entry_t *match = LH_NULL;
    lh_bool_t ambiguous = LH_FALSE;
    for (lh_size_t i = 0; i < count; ++i)
    {
        const cnor_device_catalog_entry_t *entry = &entries[i];
        if (!entry->compatible || !entry->compatible[0] || !entry->locator || !entry->locator[0] ||
            !entry->module_id || !entry->algorithm || !entry->key)
        {
            return CNOR_CATALOG_INVALID;
        }
        lh_size_t rank = cnor_device_compatible_rank(device, entry->compatible);
        if (rank == LH_SIZE_MAX)
        {
            continue;
        }
        if (rank < best)
        {
            best = rank;
            match = entry;
            ambiguous = LH_FALSE;
        }
        else if (rank == best)
        {
            ambiguous = LH_TRUE;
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
    if (cnor_device_unbind(&instance->binding) != CNOR_BINDING_OK ||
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
        instance->resolver = LH_NULL;
    }
    if (instance->image.prepared)
    {
        cnor_status_t status = cnor_module_image_unload(&instance->image);
        if (status != CNOR_OK)
        {
            return status == CNOR_BUSY ? CNOR_CATALOG_BUSY : CNOR_CATALOG_CLEANUP_FAILED;
        }
    }
    instance->self = LH_NULL;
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
    instance->busy = LH_FALSE;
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
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < entry->bindings->export_count; ++i)
    {
        const cnor_service_capability_t *capability = &entry->bindings->exports[i];
        if (capability->version == CNOR_DEVICE_DRIVER_VERSION &&
            lh_text_equal(capability->contract, CNOR_DEVICE_DRIVER_CONTRACT) &&
            capability->interface)
        {
            return LH_TRUE;
        }
    }
    return LH_FALSE;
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
            const cnor_device_t *device, const cnor_device_catalog_entry_t *entry,
            void *driver_context)
{
    if (cnor_module_runtime_acquire_service(runtime, entry->module_id, CNOR_DEVICE_DRIVER_CONTRACT,
                                            CNOR_DEVICE_DRIVER_VERSION,
                                            &instance->lease) != CNOR_SERVICE_OK)
    {
        return fail(instance, CNOR_CATALOG_BIND_FAILED);
    }
    const cnor_driver_t *driver = cnor_service_interface(&instance->lease);
    if (!driver ||
        cnor_device_compatible_rank(device, driver->compatible) !=
            cnor_device_compatible_rank(device, entry->compatible) ||
        cnor_device_bind(&instance->binding, device, &driver, 1, driver_context) != CNOR_BINDING_OK)
    {
        return fail(instance, CNOR_CATALOG_BIND_FAILED);
    }
    instance->busy = LH_FALSE;
    return CNOR_CATALOG_OK;
}

cnor_device_catalog_status_t
cnor_device_catalog_attach(cnor_device_catalog_binding_t *instance, cnor_module_runtime_t *runtime,
                           const cnor_device_t *device, const cnor_device_catalog_entry_t *entries,
                           lh_size_t count, const cnor_device_catalog_source_t *source,
                           lh_uint8_t *scratch, lh_size_t capacity,
                           const cnor_module_verifier_t *verifier, void *driver_context)
{
    if (!instance || !runtime || !source || !source->read || !scratch || !capacity || !verifier ||
        !verifier->verify || (instance->self && instance->self != instance))
    {
        return CNOR_CATALOG_INVALID;
    }
    if (runtime->busy || instance->self || instance->busy || instance->image.prepared ||
        instance->lease.registry || instance->binding.driver)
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
    instance->busy = LH_TRUE;
    if (cnor_module_runtime_acquire(runtime, entry->module_id, &instance->lease))
    {
        return fail(instance, CNOR_CATALOG_BUSY);
    }
    lh_size_t size = 0;
    if (!source->read(source->context, entry->locator, scratch, capacity, &size) || !size ||
        size > capacity)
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
                                    cnor_module_runtime_t *runtime, const cnor_device_t *device,
                                    const cnor_device_catalog_entry_t *entries, lh_size_t count,
                                    cnor_module_resolver_t *resolver,
                                    cnor_module_resolver_slot_t *slots, lh_size_t slot_count,
                                    const cnor_module_resolver_spec_t *specs, lh_size_t spec_count,
                                    const cnor_device_catalog_source_t *source, lh_uint8_t *scratch,
                                    lh_size_t capacity, const cnor_module_verifier_t *verifier,
                                    void *driver_context)
{
    if (!instance || !runtime || !resolver || !slots || !slot_count || !specs || !spec_count ||
        spec_count > LH_SIZE_MAX / sizeof(*specs) || !source || !source->read || !scratch ||
        !capacity || !verifier || !verifier->verify ||
        (instance->self && instance->self != instance))
    {
        return CNOR_CATALOG_INVALID;
    }
    if (instance->self || instance->busy || instance->image.prepared || instance->lease.registry ||
        instance->binding.driver || instance->resolver || resolver->self || resolver->busy ||
        runtime->busy)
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
    const cnor_module_resolver_spec_t *root = LH_NULL;
    for (lh_size_t i = 0; i < spec_count; ++i)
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
        !lh_text_equal(root->locator, entry->locator) || root->backend != entry->backend ||
        root->context != entry->module_context || root->bindings != entry->bindings ||
        !driver_plan(entry))
    {
        return CNOR_CATALOG_INVALID;
    }
    instance->self = instance;
    instance->busy = LH_TRUE;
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
    instance->busy = LH_TRUE;
    cnor_device_catalog_status_t status = cleanup(instance);
    instance->busy = LH_FALSE;
    return status;
}
