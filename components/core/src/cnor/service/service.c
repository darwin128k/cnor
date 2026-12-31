/**
 * @file
 * @brief Bounded service tree, exact capability matching and live lease ownership.
 */
#include "cnor/service.h"
#include "cnor/text.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Locate a published identity within a valid registry.
 * @param[in] registry Initialized registry.
 * @param[in] id Nonzero identity to find.
 * @return Slot index, or SIZE_MAX when absent.
 */
static cnor_size_t
find(const cnor_service_registry_t *registry, cnor_uint32_t id)
{
    for (cnor_size_t i = 0; i < registry->count; ++i)
    {
        if (registry->slots[i]->id == id)
        {
            return i;
        }
    }
    return CNOR_SIZE_MAX;
}

/**
 * @brief Check structural validity of immutable service metadata.
 * @param[in] service Readable trusted descriptor.
 * @return true when identities, arrays and capability keys are valid.
 */
static cnor_bool_t
valid(const cnor_service_t *service)
{
    if (!service || !service->id || service->id == service->parent ||
        (service->requires_count && !service->requires) ||
        (service->capability_count && !service->capabilities) ||
        service->requires_count > CNOR_SIZE_MAX / sizeof(*service->requires) ||
        service->capability_count > CNOR_SIZE_MAX / sizeof(*service->capabilities))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < service->requires_count; ++i)
    {
        cnor_uint32_t id = service->
                               requires[
                                   i];
        if (!id || id == service->id || id == service->parent)
        {
            return CNOR_FALSE;
        }
        for (cnor_size_t j = 0; j < i; ++j)
        {
            if (id == service->requires[j])
            {
                return CNOR_FALSE;
            }
        }
    }
    for (cnor_size_t i = 0; i < service->capability_count; ++i)
    {
        const cnor_service_capability_t *capability = &service->capabilities[i];
        if (!capability->contract || !*capability->contract || !capability->version ||
            !capability->interface)
        {
            return CNOR_FALSE;
        }
        for (cnor_size_t j = 0; j < i; ++j)
        {
            if (capability->version == service->capabilities[j].version &&
                cnor_text_equal(capability->contract, service->capabilities[j].contract))
            {
                return CNOR_FALSE;
            }
        }
    }
    return CNOR_TRUE;
}

/**
 * @brief Check whether an acquired lease is tracked by exact storage identity.
 * @param[in] lease Lease with a live registry pointer.
 * @return true if this exact lease is linked.
 */
static cnor_bool_t
tracked(const cnor_service_lease_t *lease)
{
    if (!lease || !lease->registry)
    {
        return CNOR_FALSE;
    }
    for (const cnor_service_lease_t *current = lease->registry->leases; current;
         current = current->next)
    {
        if (current == lease)
        {
            return CNOR_TRUE;
        }
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_service_init(cnor_service_registry_t *registry, const cnor_service_t **slots,
                  cnor_size_t capacity)
{
    if (!registry || !slots || !capacity || capacity > CNOR_SIZE_MAX / sizeof(*slots))
    {
        return CNOR_FALSE;
    }
    registry->slots = slots;
    registry->capacity = capacity;
    registry->count = 0;
    registry->leases = CNOR_NULL;
    return CNOR_TRUE;
}

cnor_service_status_t
cnor_service_publish(cnor_service_registry_t *registry, const cnor_service_t *service)
{
    if (!registry || !registry->slots || !valid(service))
    {
        return CNOR_SERVICE_INVALID;
    }
    if (find(registry, service->id) != CNOR_SIZE_MAX)
    {
        return CNOR_SERVICE_DUPLICATE;
    }
    if (service->parent && find(registry, service->parent) == CNOR_SIZE_MAX)
    {
        return CNOR_SERVICE_DEPENDENCY;
    }
    for (cnor_size_t i = 0; i < service->requires_count; ++i)
    {
        if (find(registry, service->requires[i]) == CNOR_SIZE_MAX)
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
cnor_service_withdraw(cnor_service_registry_t *registry, cnor_uint32_t id)
{
    if (!registry || !registry->slots || !id)
    {
        return CNOR_SERVICE_INVALID;
    }
    cnor_size_t index = find(registry, id);
    if (index == CNOR_SIZE_MAX)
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
    for (cnor_size_t i = 0; i < registry->count; ++i)
    {
        const cnor_service_t *service = registry->slots[i];
        if (service->parent == id)
        {
            return CNOR_SERVICE_BUSY;
        }
        for (cnor_size_t j = 0; j < service->requires_count; ++j)
        {
            if (service->requires[j] == id)
            {
                return CNOR_SERVICE_BUSY;
            }
        }
    }
    --registry->count;
    for (cnor_size_t i = index; i < registry->count; ++i)
    {
        registry->slots[i] = registry->slots[i + 1u];
    }
    registry->slots[registry->count] = CNOR_NULL;
    return CNOR_SERVICE_OK;
}

cnor_bool_t
cnor_service_child(const cnor_service_registry_t *registry, cnor_uint32_t parent,
                   cnor_uint32_t after, cnor_uint32_t *id)
{
    if (!registry || !registry->slots || !id)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t best = 0;
    for (cnor_size_t i = 0; i < registry->count; ++i)
    {
        const cnor_service_t *service = registry->slots[i];
        if (service->parent == parent && service->id > after && (!best || service->id < best))
        {
            best = service->id;
        }
    }
    if (!best)
    {
        return CNOR_FALSE;
    }
    *id = best;
    return CNOR_TRUE;
}

cnor_service_status_t
cnor_service_acquire(cnor_service_registry_t *registry, cnor_uint32_t id, const char *contract,
                     cnor_uint32_t version, cnor_service_lease_t *lease)
{
    if (!registry || !registry->slots || !id || !contract || !*contract || !version || !lease)
    {
        return CNOR_SERVICE_INVALID;
    }
    if (lease->registry)
    {
        return CNOR_SERVICE_BUSY;
    }
    cnor_size_t index = find(registry, id);
    if (index == CNOR_SIZE_MAX)
    {
        return CNOR_SERVICE_NOT_FOUND;
    }
    const cnor_service_t *service = registry->slots[index];
    for (cnor_size_t i = 0; i < service->capability_count; ++i)
    {
        const cnor_service_capability_t *capability = &service->capabilities[i];
        if (capability->version == version && cnor_text_equal(capability->contract, contract))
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
    return tracked(lease) ? lease->capability->interface : CNOR_NULL;
}

cnor_bool_t
cnor_service_release(cnor_service_lease_t *lease)
{
    if (!lease)
    {
        return CNOR_FALSE;
    }
    if (!lease->registry)
    {
        return CNOR_TRUE;
    }
    cnor_service_lease_t **link = &lease->registry->leases;
    while (*link && *link != lease)
    {
        link = &(*link)->next;
    }
    if (!*link)
    {
        return CNOR_FALSE;
    }
    *link = lease->next;
    lease->registry = CNOR_NULL;
    lease->next = CNOR_NULL;
    lease->id = 0;
    lease->capability = CNOR_NULL;
    return CNOR_TRUE;
}
