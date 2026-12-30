/**
 * @file
 * @brief Bounded service tree, exact capability matching and live lease ownership.
 */
#include "cnor/service.h"
#include "cnor/text.h"

/**
 * @brief Locate a published identity within a valid registry.
 * @param[in] registry Initialized registry.
 * @param[in] id Nonzero identity to find.
 * @return Slot index, or SIZE_MAX when absent.
 */
static size_t
find(const cnor_service_registry_t *registry, uint32_t id)
{
    for (size_t i = 0; i < registry->count; ++i)
    {
        if (registry->slots[i]->id == id)
        {
            return i;
        }
    }
    return SIZE_MAX;
}

/**
 * @brief Check structural validity of immutable service metadata.
 * @param[in] service Readable trusted descriptor.
 * @return true when identities, arrays and capability keys are valid.
 */
static bool
valid(const cnor_service_t *service)
{
    if (!service || !service->id || service->id == service->parent ||
        (service->requires_count && !service->requires) ||
        (service->capability_count && !service->capabilities) ||
        service->requires_count > SIZE_MAX / sizeof(*service->requires) ||
        service->capability_count > SIZE_MAX / sizeof(*service->capabilities))
    {
        return false;
    }
    for (size_t i = 0; i < service->requires_count; ++i)
    {
        uint32_t id = service->
                          requires[
                              i];
        if (!id || id == service->id || id == service->parent)
        {
            return false;
        }
        for (size_t j = 0; j < i; ++j)
        {
            if (id == service->requires[j])
            {
                return false;
            }
        }
    }
    for (size_t i = 0; i < service->capability_count; ++i)
    {
        const cnor_service_capability_t *capability = &service->capabilities[i];
        if (!capability->contract || !*capability->contract || !capability->version ||
            !capability->interface)
        {
            return false;
        }
        for (size_t j = 0; j < i; ++j)
        {
            if (capability->version == service->capabilities[j].version &&
                cnor_text_equal(capability->contract, service->capabilities[j].contract))
            {
                return false;
            }
        }
    }
    return true;
}

/**
 * @brief Check whether an acquired lease is tracked by exact storage identity.
 * @param[in] lease Lease with a live registry pointer.
 * @return true if this exact lease is linked.
 */
static bool
tracked(const cnor_service_lease_t *lease)
{
    if (!lease || !lease->registry)
    {
        return false;
    }
    for (const cnor_service_lease_t *current = lease->registry->leases; current;
         current = current->next)
    {
        if (current == lease)
        {
            return true;
        }
    }
    return false;
}

bool
cnor_service_init(cnor_service_registry_t *registry, const cnor_service_t **slots, size_t capacity)
{
    if (!registry || !slots || !capacity || capacity > SIZE_MAX / sizeof(*slots))
    {
        return false;
    }
    registry->slots = slots;
    registry->capacity = capacity;
    registry->count = 0;
    registry->leases = NULL;
    return true;
}

cnor_service_status_t
cnor_service_publish(cnor_service_registry_t *registry, const cnor_service_t *service)
{
    if (!registry || !registry->slots || !valid(service))
    {
        return CNOR_SERVICE_INVALID;
    }
    if (find(registry, service->id) != SIZE_MAX)
    {
        return CNOR_SERVICE_DUPLICATE;
    }
    if (service->parent && find(registry, service->parent) == SIZE_MAX)
    {
        return CNOR_SERVICE_DEPENDENCY;
    }
    for (size_t i = 0; i < service->requires_count; ++i)
    {
        if (find(registry, service->requires[i]) == SIZE_MAX)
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
cnor_service_withdraw(cnor_service_registry_t *registry, uint32_t id)
{
    if (!registry || !registry->slots || !id)
    {
        return CNOR_SERVICE_INVALID;
    }
    size_t index = find(registry, id);
    if (index == SIZE_MAX)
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
    for (size_t i = 0; i < registry->count; ++i)
    {
        const cnor_service_t *service = registry->slots[i];
        if (service->parent == id)
        {
            return CNOR_SERVICE_BUSY;
        }
        for (size_t j = 0; j < service->requires_count; ++j)
        {
            if (service->requires[j] == id)
            {
                return CNOR_SERVICE_BUSY;
            }
        }
    }
    --registry->count;
    for (size_t i = index; i < registry->count; ++i)
    {
        registry->slots[i] = registry->slots[i + 1u];
    }
    registry->slots[registry->count] = NULL;
    return CNOR_SERVICE_OK;
}

bool
cnor_service_child(const cnor_service_registry_t *registry, uint32_t parent, uint32_t after,
                   uint32_t *id)
{
    if (!registry || !registry->slots || !id)
    {
        return false;
    }
    uint32_t best = 0;
    for (size_t i = 0; i < registry->count; ++i)
    {
        const cnor_service_t *service = registry->slots[i];
        if (service->parent == parent && service->id > after && (!best || service->id < best))
        {
            best = service->id;
        }
    }
    if (!best)
    {
        return false;
    }
    *id = best;
    return true;
}

cnor_service_status_t
cnor_service_acquire(cnor_service_registry_t *registry, uint32_t id, const char *contract,
                     uint32_t version, cnor_service_lease_t *lease)
{
    if (!registry || !registry->slots || !id || !contract || !*contract || !version || !lease)
    {
        return CNOR_SERVICE_INVALID;
    }
    if (lease->registry)
    {
        return CNOR_SERVICE_BUSY;
    }
    size_t index = find(registry, id);
    if (index == SIZE_MAX)
    {
        return CNOR_SERVICE_NOT_FOUND;
    }
    const cnor_service_t *service = registry->slots[index];
    for (size_t i = 0; i < service->capability_count; ++i)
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
    return tracked(lease) ? lease->capability->interface : NULL;
}

bool
cnor_service_release(cnor_service_lease_t *lease)
{
    if (!lease)
    {
        return false;
    }
    if (!lease->registry)
    {
        return true;
    }
    cnor_service_lease_t **link = &lease->registry->leases;
    while (*link && *link != lease)
    {
        link = &(*link)->next;
    }
    if (!*link)
    {
        return false;
    }
    *link = lease->next;
    lease->registry = NULL;
    lease->next = NULL;
    lease->id = 0;
    lease->capability = NULL;
    return true;
}
