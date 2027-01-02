/**
 * @file
 * @brief Bounded graph preflight, authenticated activation and retryable rollback.
 */
#include "lh/core/math/ops.h"
#include "cnor/module/resolver.h"
#include "cnor/module/image/parse.h"
#include "cnor/module/image/signed.h"
#include "cnor/service.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Find one discovered node.
 * @param[in] resolver Live graph.
 * @param[in] id Node identity.
 * @return Stable matching slot or null.
 */
static cnor_module_resolver_slot_t *
lookup(const cnor_module_resolver_t *resolver, lh_u32_t id)
{
    for (lh_usize_t i = 0; i < resolver->count; ++i)
    {
        if (resolver->slots[i].id == id)
        {
            return &resolver->slots[i];
        }
    }
    return lh_null;
}

/**
 * @brief Compare immutable ordered dependency arrays.
 * @param[in] spec Trusted graph node.
 * @param[in] module Built-in descriptor.
 * @return true for exact identity and dependency declarations.
 */
static lh_bool_t
builtin_matches(const cnor_module_resolver_spec_t *spec, const cnor_module_t *module)
{
    if (module->id != spec->id || module->version != CNOR_MODULE_VERSION || !module->start ||
        !module->stop || module->requires_count != spec->requires_count ||
        (module->requires_count && !module->requires))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < spec->requires_count; ++i)
    {
        if (spec->requires[i] != module->requires[i])
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

/**
 * @brief Check a newly reachable trusted graph specification.
 * @param[in] spec Trusted node.
 * @return true for an exact valid activation plan.
 */
static lh_bool_t
valid_spec(const cnor_module_resolver_spec_t *spec)
{
    if (!spec || !spec->id || spec->requires_count > CNOR_MODULE_IMAGE_MAX_REQUIRES ||
        (spec->requires_count && !spec->requires) ||
        !cnor_module_runtime_bindings_valid(spec->id, spec->bindings))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < spec->requires_count; ++i)
    {
        if (!spec->requires[i] || spec->requires[i] == spec->id)
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            if (spec->requires[i] == spec->requires[j])
            {
                return lh_bool_false;
            }
        }
    }
    if (spec->builtin)
    {
        return !spec->locator && !spec->algorithm && !spec->key && !spec->backend &&
               builtin_matches(spec, spec->builtin);
    }
    return spec->locator && spec->locator[0] && spec->algorithm && spec->key && spec->backend &&
           spec->backend->stage && spec->backend->release && spec->backend->machine &&
           lh_math_is_power_of_two(spec->backend->alignment);
}

/**
 * @brief Discover or pin one dependency without invoking activation callbacks.
 * @param[in,out] resolver Live graph.
 * @param[in] specs Trusted catalog.
 * @param[in] count Specification count.
 * @param[in] id Requested node identity.
 * @param[in] root True if this is the requested root.
 * @return Explicit discovery result.
 */
static cnor_status_t
discover(cnor_module_resolver_t *resolver, const cnor_module_resolver_spec_t *specs,
         lh_usize_t count, lh_u32_t id, lh_bool_t root)
{
    if (lookup(resolver, id))
    {
        return CNOR_OK;
    }
    if (resolver->count == resolver->capacity)
    {
        return CNOR_CAPACITY;
    }
    cnor_module_resolver_slot_t *slot = &resolver->slots[resolver->count];
    if (lh_ref_set_ref_get_owner(&slot->borrowed.reference) || slot->entry.owner ||
        slot->image.prepared)
    {
        return CNOR_INVALID;
    }
    slot->id = id;
    slot->spec = lh_null;
    slot->sequence = 0;
    if (cnor_module_runtime_acquire(resolver->runtime, id, &slot->borrowed))
    {
        ++resolver->count;
        return root ? CNOR_BUSY : CNOR_OK;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        if (specs[i].id == id)
        {
            slot->spec = &specs[i];
            break;
        }
    }
    if (!slot->spec)
    {
        return CNOR_DEPENDENCY;
    }
    if (!valid_spec(slot->spec))
    {
        return CNOR_INVALID;
    }
    ++resolver->count;
    return CNOR_OK;
}

/**
 * @brief Verify a required exact interface before starting the graph.
 * @param[in,out] resolver Live graph.
 * @param[in] import Required interface key.
 * @return true when the live or planned provider supports the exact interface.
 */
static lh_bool_t
has_import(cnor_module_resolver_t *resolver, const cnor_module_import_t *import)
{
    cnor_module_resolver_slot_t *slot = lookup(resolver, import->provider);
    if (!slot)
    {
        return lh_bool_false;
    }
    if (lh_ref_set_ref_get_owner(&slot->borrowed.reference))
    {
        cnor_service_lease_t lease = {0};
        if (cnor_module_runtime_acquire_service(resolver->runtime, import->provider,
                                                import->contract, import->version,
                                                &lease) != CNOR_SERVICE_OK)
        {
            return lh_bool_false;
        }
        return cnor_module_runtime_release(resolver->runtime, &lease);
    }
    const cnor_module_bindings_t *bindings = slot->spec->bindings;
    if (bindings)
    {
        for (lh_usize_t i = 0; i < bindings->export_count; ++i)
        {
            if (bindings->exports[i].version == import->version &&
                lh_str_ptr_equals(bindings->exports[i].contract, import->contract, lh_bool_false))
            {
                return lh_bool_true;
            }
        }
    }
    return lh_bool_false;
}

/**
 * @brief Determine whether one node's prerequisites have been ordered or borrowed.
 * @param[in] resolver Live graph.
 * @param[in] spec Node to order.
 * @return true when all prerequisite nodes are available.
 */
static lh_bool_t
ready(const cnor_module_resolver_t *resolver, const cnor_module_resolver_spec_t *spec)
{
    for (lh_usize_t i = 0; i < spec->requires_count; ++i)
    {
        cnor_module_resolver_slot_t *dep = lookup(resolver, spec->requires[i]);
        if (!dep || (!lh_ref_set_ref_get_owner(&dep->borrowed.reference) && !dep->sequence))
        {
            return lh_bool_false;
        }
    }
    if (spec->bindings)
    {
        for (lh_usize_t i = 0; i < spec->bindings->import_count; ++i)
        {
            cnor_module_resolver_slot_t *dep =
                lookup(resolver, spec->bindings->imports[i].provider);
            if (!dep || (!lh_ref_set_ref_get_owner(&dep->borrowed.reference) && !dep->sequence))
            {
                return lh_bool_false;
            }
        }
    }
    return lh_bool_true;
}

/**
 * @brief Construct a bounded topological order without recursion.
 * @param[in,out] resolver Live graph.
 * @param[in] specs Trusted graph declarations.
 * @param[in] count Specification count.
 * @param[in] root Requested root identity.
 * @return CNOR_OK or structural graph failure before module execution.
 */
static cnor_status_t
plan(cnor_module_resolver_t *resolver, const cnor_module_resolver_spec_t *specs, lh_usize_t count,
     lh_u32_t root)
{
    cnor_status_t status = discover(resolver, specs, count, root, lh_bool_true);
    for (lh_usize_t i = 0; status == CNOR_OK && i < resolver->count; ++i)
    {
        const cnor_module_resolver_spec_t *spec = resolver->slots[i].spec;
        if (!spec)
        {
            continue;
        }
        for (lh_usize_t j = 0; status == CNOR_OK && j < spec->requires_count; ++j)
        {
            status = discover(resolver, specs, count, spec->requires[j], lh_bool_false);
        }
        if (spec->bindings)
        {
            for (lh_usize_t j = 0; status == CNOR_OK && j < spec->bindings->import_count; ++j)
            {
                const cnor_module_import_t *import = &spec->bindings->imports[j];
                status = discover(resolver, specs, count, import->provider, lh_bool_false);
                if (status == CNOR_OK && !has_import(resolver, import))
                {
                    status = CNOR_DEPENDENCY;
                }
            }
        }
    }
    if (status != CNOR_OK)
    {
        return status;
    }
    lh_usize_t pending = 0;
    for (lh_usize_t i = 0; i < resolver->count; ++i)
    {
        if (resolver->slots[i].spec)
        {
            ++pending;
        }
    }
    while (resolver->ordered < pending)
    {
        lh_usize_t before = resolver->ordered;
        for (lh_usize_t i = 0; i < resolver->count; ++i)
        {
            cnor_module_resolver_slot_t *slot = &resolver->slots[i];
            if (slot->spec && !slot->sequence && ready(resolver, slot->spec))
            {
                slot->sequence = ++resolver->ordered;
            }
        }
        if (before == resolver->ordered)
        {
            return CNOR_DEPENDENCY;
        }
    }
    return CNOR_OK;
}

/**
 * @brief Activate one ordered node after exact signed metadata checks.
 * @param[in,out] resolver Live transaction.
 * @param[in,out] slot Ordered node.
 * @param[in] source Complete-image source.
 * @param[out] scratch Exclusive buffer.
 * @param[in] bytes Capacity in bytes.
 * @param[in] verifier Trusted signature verifier.
 * @return Explicit activation result.
 */
static cnor_status_t
activate(cnor_module_resolver_t *resolver, cnor_module_resolver_slot_t *slot,
         const cnor_module_source_t *source, lh_u8_t *scratch, lh_usize_t bytes,
         const cnor_module_verifier_t *verifier)
{
    const cnor_module_resolver_spec_t *spec = slot->spec;
    if (spec->builtin)
    {
        return cnor_module_runtime_start_bound(resolver->runtime, &slot->entry, spec->builtin,
                                               spec->bindings);
    }
    lh_usize_t length = 0;
    if (!source || !source->read || !scratch || !bytes || !verifier || !verifier->verify ||
        !cnor_load_source_read(source, spec->locator, scratch, bytes, &length))
    {
        return CNOR_LOAD_FAILED;
    }
    cnor_module_signed_view_t signed_view;
    cnor_module_image_view_t view;
    if (cnor_module_image_authenticate(scratch, length, verifier, &signed_view) != CNOR_OK ||
        signed_view.algorithm != spec->algorithm || signed_view.key != spec->key ||
        !cnor_module_image_parse(signed_view.bytes, signed_view.size, spec->backend->machine,
                                 spec->backend->alignment, &view) ||
        view.id != spec->id || view.stop == CNOR_MODULE_IMAGE_NO_STOP ||
        view.requires_count != spec->requires_count ||
        !cnor_module_image_matches(&view, spec->bindings))
    {
        return CNOR_AUTH_FAILED;
    }
    for (lh_usize_t i = 0; i < spec->requires_count; ++i)
    {
        if (cnor_module_image_requirement(&view, i) != spec->requires[i])
        {
            return CNOR_AUTH_FAILED;
        }
    }
    return cnor_module_image_load_bound(&slot->image, resolver->runtime, signed_view.bytes,
                                        signed_view.size, spec->backend, spec->context,
                                        spec->bindings);
}

/**
 * @brief Find one ordered node by its activation sequence.
 * @param[in] resolver Live graph.
 * @param[in] sequence Nonzero order number.
 * @return Stable ordered slot or null.
 */
static cnor_module_resolver_slot_t *
ordered_slot(const cnor_module_resolver_t *resolver, lh_usize_t sequence)
{
    for (lh_usize_t i = 0; i < resolver->count; ++i)
    {
        if (resolver->slots[i].sequence == sequence)
        {
            return &resolver->slots[i];
        }
    }
    return lh_null;
}

/**
 * @brief Drain new nodes in reverse order and then release borrowed prerequisites.
 * @param[in,out] resolver Live transaction with operation guard held.
 * @return Explicit cleanup status.
 */
static cnor_status_t
drain(cnor_module_resolver_t *resolver)
{
    while (resolver->ordered)
    {
        cnor_module_resolver_slot_t *slot = ordered_slot(resolver, resolver->ordered);
        cnor_status_t status = CNOR_OK;
        if (!slot)
        {
            return CNOR_INVALID;
        }
        if (slot->image.prepared)
        {
            status = cnor_module_image_unload(&slot->image);
        }
        else if (slot->entry.owner)
        {
            status = cnor_module_runtime_stop(&slot->entry);
        }
        if (status != CNOR_OK)
        {
            return status;
        }
        --resolver->ordered;
    }
    for (lh_usize_t i = 0; i < resolver->count; ++i)
    {
        if (!cnor_module_runtime_release(resolver->runtime, &resolver->slots[i].borrowed))
        {
            return CNOR_RELEASE_FAILED;
        }
    }
    resolver->count = 0;
    resolver->self = lh_null;
    resolver->runtime = lh_null;
    resolver->slots = lh_null;
    resolver->capacity = 0;
    return CNOR_OK;
}

cnor_status_t
cnor_module_resolver_load(cnor_module_resolver_t *resolver, cnor_module_runtime_t *runtime,
                          cnor_module_resolver_slot_t *slots, lh_usize_t capacity,
                          const cnor_module_resolver_spec_t *specs, lh_usize_t count, lh_u32_t root,
                          const cnor_module_source_t *source, lh_u8_t *scratch, lh_usize_t bytes,
                          const cnor_module_verifier_t *verifier)
{
    if (!resolver || !runtime || !slots || !capacity || !specs || !count || !root ||
        capacity > LH_USIZE_T_MAX / sizeof(*slots) || count > LH_USIZE_T_MAX / sizeof(*specs) ||
        (resolver->self && resolver->self != resolver))
    {
        return CNOR_INVALID;
    }
    if (resolver->self || resolver->busy || runtime->busy)
    {
        return CNOR_BUSY;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        if (!specs[i].id)
        {
            return CNOR_INVALID;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            if (specs[i].id == specs[j].id)
            {
                return CNOR_DUPLICATE;
            }
        }
    }
    resolver->self = resolver;
    resolver->busy = lh_bool_true;
    resolver->runtime = runtime;
    resolver->slots = slots;
    resolver->capacity = capacity;
    resolver->count = 0;
    resolver->ordered = 0;
    cnor_status_t status = plan(resolver, specs, count, root);
    if (status == CNOR_OK && resolver->ordered > cnor_module_runtime_available(runtime))
    {
        status = CNOR_CAPACITY;
    }
    if (status == CNOR_OK)
    {
        for (lh_usize_t i = 0; i < resolver->count; ++i)
        {
            const cnor_module_resolver_spec_t *spec = resolver->slots[i].spec;
            if (spec && !spec->builtin &&
                (!source || !source->read || !scratch || !bytes || !verifier || !verifier->verify))
            {
                status = CNOR_INVALID;
                break;
            }
        }
    }
    for (lh_usize_t i = 1; status == CNOR_OK && i <= resolver->ordered; ++i)
    {
        status = activate(resolver, ordered_slot(resolver, i), source, scratch, bytes, verifier);
    }
    for (lh_usize_t i = 0; i < resolver->count; ++i)
    {
        resolver->slots[i].spec = lh_null;
    }
    if (status != CNOR_OK)
    {
        cnor_status_t cleanup = drain(resolver);
        if (cleanup != CNOR_OK)
        {
            status = cleanup;
        }
    }
    resolver->busy = lh_bool_false;
    return status;
}

cnor_status_t
cnor_module_resolver_unload(cnor_module_resolver_t *resolver)
{
    if (!resolver || (resolver->self && resolver->self != resolver))
    {
        return CNOR_INVALID;
    }
    if (resolver->busy)
    {
        return CNOR_BUSY;
    }
    if (!resolver->self)
    {
        return CNOR_OK;
    }
    resolver->busy = lh_bool_true;
    cnor_status_t status = drain(resolver);
    resolver->busy = lh_bool_false;
    return status;
}
