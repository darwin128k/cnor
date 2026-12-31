/**
 * @file
 * @brief Bounded service tree, exact capability matching and live lease ownership.
 */
#include "cnor/service.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Locate a published identity within a valid registry.
 * @param[in] registry Initialized registry.
 * @param[in] id Nonzero identity to find.
 * @return Slot index, or SIZE_MAX when absent.
 */
static lh_usize_t
find(const cnor_service_registry_t *registry, lh_u32_t id)
{
    for (lh_usize_t i = 0; i < registry->count; ++i)
    {
        if (registry->slots[i]->id == id)
        {
            return i;
        }
    }
    return LH_USIZE_T_MAX;
}

/**
 * @brief Check structural validity of immutable service metadata.
 * @param[in] service Readable trusted descriptor.
 * @return true when identities, arrays and capability keys are valid.
 */
static lh_bool_t
valid(const cnor_service_t *service)
{
    if (!service || !service->id || service->id == service->parent ||
        (service->requires_count && !service->requires) ||
        (service->capability_count && !service->capabilities) ||
        service->requires_count > LH_USIZE_T_MAX / sizeof(*service->requires) ||
        service->capability_count > LH_USIZE_T_MAX / sizeof(*service->capabilities))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < service->requires_count; ++i)
    {
        lh_u32_t id = service->
                          requires[
                              i];
        if (!id || id == service->id || id == service->parent)
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            if (id == service->requires[j])
            {
                return lh_bool_false;
            }
        }
    }
    for (lh_usize_t i = 0; i < service->capability_count; ++i)
    {
        const cnor_service_capability_t *capability = &service->capabilities[i];
        if (!capability->contract || !*capability->contract || !capability->version ||
            !capability->interface)
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            if (capability->version == service->capabilities[j].version &&
                lh_str_ptr_equals(capability->contract, service->capabilities[j].contract,
                                  lh_bool_false))
            {
                return lh_bool_false;
            }
        }
    }
    return lh_bool_true;
}

/**
 * @brief Check whether an acquired lease is tracked by exact storage identity.
 * @param[in] lease Lease with a live registry pointer.
 * @return true if this exact lease is linked.
 */
static lh_bool_t
tracked(const cnor_service_lease_t *lease)
{
    if (!lease || !lease->registry)
    {
        return lh_bool_false;
    }
    for (const cnor_service_lease_t *current = lease->registry->leases; current;
         current = current->next)
    {
        if (current == lease)
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

lh_bool_t
cnor_service_init(cnor_service_registry_t *registry, const cnor_service_t **slots,
                  lh_usize_t capacity)
{
    if (!registry || !slots || !capacity || capacity > LH_USIZE_T_MAX / sizeof(*slots))
    {
        return lh_bool_false;
    }
    registry->slots = slots;
    registry->capacity = capacity;
    registry->count = 0;
    registry->leases = lh_null;
    return lh_bool_true;
}

cnor_service_status_t
cnor_service_publish(cnor_service_registry_t *registry, const cnor_service_t *service)
{
    if (!registry || !registry->slots || !valid(service))
    {
        return CNOR_SERVICE_INVALID;
    }
    if (find(registry, service->id) != LH_USIZE_T_MAX)
    {
        return CNOR_SERVICE_DUPLICATE;
    }
    if (service->parent && find(registry, service->parent) == LH_USIZE_T_MAX)
    {
        return CNOR_SERVICE_DEPENDENCY;
    }
    for (lh_usize_t i = 0; i < service->requires_count; ++i)
    {
        if (find(registry, service->requires[i]) == LH_USIZE_T_MAX)
        {
            return CNOR_SERVICE_DEPENDENCY;
        }
    }
    if (registry->count == registry->capacity)
    {
        return CNOR_SERVICE_CAPACITY;
    }
    registry->slots[registry->count++] = service;
    return CNOR_SERVICE_OK;
}

cnor_service_status_t
cnor_service_withdraw(cnor_service_registry_t *registry, lh_u32_t id)
{
    if (!registry || !registry->slots || !id)
    {
        return CNOR_SERVICE_INVALID;
    }
    lh_usize_t index = find(registry, id);
    if (index == LH_USIZE_T_MAX)
    {
        return CNOR_SERVICE_NOT_FOUND;
    }
    for (const cnor_service_lease_t *lease = registry->leases; lease; lease = lease->next)
    {
        if (lease->id == id)
        {
            return CNOR_SERVICE_BUSY;
        }
    }
    for (lh_usize_t i = 0; i < registry->count; ++i)
    {
        const cnor_service_t *service = registry->slots[i];
        if (service->parent == id)
        {
            return CNOR_SERVICE_BUSY;
        }
        for (lh_usize_t j = 0; j < service->requires_count; ++j)
        {
            if (service->requires[j] == id)
            {
                return CNOR_SERVICE_BUSY;
            }
        }
    }
    --registry->count;
    for (lh_usize_t i = index; i < registry->count; ++i)
    {
        registry->slots[i] = registry->slots[i + 1u];
    }
    registry->slots[registry->count] = lh_null;
    return CNOR_SERVICE_OK;
}

lh_bool_t
cnor_service_child(const cnor_service_registry_t *registry, lh_u32_t parent, lh_u32_t after,
                   lh_u32_t *id)
{
    if (!registry || !registry->slots || !id)
    {
        return lh_bool_false;
    }
    lh_u32_t best = 0;
    for (lh_usize_t i = 0; i < registry->count; ++i)
    {
        const cnor_service_t *service = registry->slots[i];
        if (service->parent == parent && service->id > after && (!best || service->id < best))
        {
            best = service->id;
        }
    }
    if (!best)
    {
        return lh_bool_false;
    }
    *id = best;
    return lh_bool_true;
}

cnor_service_status_t
cnor_service_acquire(cnor_service_registry_t *registry, lh_u32_t id, const char *contract,
                     lh_u32_t version, cnor_service_lease_t *lease)
{
    if (!registry || !registry->slots || !id || !contract || !*contract || !version || !lease)
    {
        return CNOR_SERVICE_INVALID;
    }
    if (lease->registry)
    {
        return CNOR_SERVICE_BUSY;
    }
    lh_usize_t index = find(registry, id);
    if (index == LH_USIZE_T_MAX)
    {
        return CNOR_SERVICE_NOT_FOUND;
    }
    const cnor_service_t *service = registry->slots[index];
    for (lh_usize_t i = 0; i < service->capability_count; ++i)
    {
        const cnor_service_capability_t *capability = &service->capabilities[i];
        if (capability->version == version &&
            lh_str_ptr_equals(capability->contract, contract, lh_bool_false))
        {
            lease->registry = registry;
            lease->next = registry->leases;
            lease->id = id;
            lease->capability = capability;
            registry->leases = lease;
            return CNOR_SERVICE_OK;
        }
    }
    return CNOR_SERVICE_NO_CAPABILITY;
}

const void *
cnor_service_interface(const cnor_service_lease_t *lease)
{
    return tracked(lease) ? lease->capability->interface : lh_null;
}

lh_bool_t
cnor_service_release(cnor_service_lease_t *lease)
{
    if (!lease)
    {
        return lh_bool_false;
    }
    if (!lease->registry)
    {
        return lh_bool_true;
    }
    cnor_service_lease_t **link = &lease->registry->leases;
    while (*link && *link != lease)
    {
        link = &(*link)->next;
    }
    if (!*link)
    {
        return lh_bool_false;
    }
    *link = lease->next;
    lease->registry = lh_null;
    lease->next = lh_null;
    lease->id = 0;
    lease->capability = lh_null;
    return lh_bool_true;
}
