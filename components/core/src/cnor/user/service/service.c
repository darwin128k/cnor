/**
 * @file
 * @brief Process-local, nonrecycling scalar handles to explicitly granted capabilities.
 */
#include "cnor/user/service.h"
#include "cnor/user/service/abi.h"
#include "cnor/service.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_bool_t
cnor_user_service_init(cnor_user_service_t *table, cnor_service_registry_t *registry,
                       const cnor_user_service_grant_t *grants, lh_usize_t count,
                       cnor_user_service_slot_t *slots, lh_usize_t capacity)
{
    if (!table || !registry || !registry->slots || (!grants && count) || !slots || !capacity ||
        capacity > LH_USIZE_T_MAX / sizeof(*slots) || count > LH_USIZE_T_MAX / sizeof(*grants))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        const cnor_user_service_grant_t *grant = &grants[i];
        if (!grant->id || !grant->service || !grant->contract || !*grant->contract ||
            !grant->version || !grant->invoke)
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            if (grant->id == grants[j].id)
            {
                return lh_bool_false;
            }
        }
    }
    table->registry = registry;
    table->grants = grants;
    table->grant_count = count;
    table->slots = slots;
    table->capacity = capacity;
    table->next = 1u;
    table->sealed = lh_bool_false;
    for (lh_usize_t i = 0; i < capacity; ++i)
    {
        slots[i].token = 0;
        slots[i].grant = lh_null;
        slots[i].lease.registry = lh_null;
        slots[i].lease.next = lh_null;
        slots[i].lease.id = 0;
        slots[i].lease.capability = lh_null;
    }
    return lh_bool_true;
}

/**
 * @brief Find an immutable policy by its process-local grant identifier.
 * @param[in] table Initialized descriptor namespace.
 * @param[in] id Requested grant ID.
 * @return Borrowed grant or null if not authorized.
 */
static const cnor_user_service_grant_t *
grant_of(const cnor_user_service_t *table, lh_u32_t id)
{
    for (lh_usize_t i = 0; i < table->grant_count; ++i)
    {
        if (table->grants[i].id == id)
        {
            return &table->grants[i];
        }
    }
    return lh_null;
}

/**
 * @brief Locate a live descriptor by its nonzero opaque token.
 * @param[in,out] table Initialized descriptor namespace.
 * @param[in] token Requested handle.
 * @return Live slot or null.
 */
static cnor_user_service_slot_t *
slot_of(cnor_user_service_t *table, lh_u32_t token)
{
    if (token)
    {
        for (lh_usize_t i = 0; i < table->capacity; ++i)
        {
            if (table->slots[i].token == token)
            {
                return &table->slots[i];
            }
        }
    }
    return lh_null;
}

/**
 * @brief Pin an authorized exact capability, without reusing issued tokens.
 * @param[in,out] table Initialized descriptor namespace.
 * @param[in] id Requested grant.
 * @return Scalar status and nonzero handle on success.
 */
static cnor_syscall_result_t
open_grant(cnor_user_service_t *table, lh_u32_t id)
{
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    const cnor_user_service_grant_t *grant = grant_of(table, id);
    if (!grant)
    {
        return result;
    }
    result.status = CNOR_SYSCALL_UNAVAILABLE;
    if (!table->next)
    {
        return result;
    }
    for (lh_usize_t i = 0; i < table->capacity; ++i)
    {
        cnor_user_service_slot_t *slot = &table->slots[i];
        if (!slot->token)
        {
            if (cnor_service_acquire(table->registry, grant->service, grant->contract,
                                     grant->version, &slot->lease) == CNOR_SERVICE_OK)
            {
                slot->grant = grant;
                slot->token = table->next++;
                result.status = CNOR_SYSCALL_OK;
                result.value = slot->token;
            }
            break;
        }
    }
    return result;
}

/**
 * @brief Release one capability before making its descriptor slot free.
 * @param[in,out] slot Live slot or empty initialized slot.
 * @return true on release, false for untracked storage.
 */
static lh_bool_t
close_slot(cnor_user_service_slot_t *slot)
{
    if (!cnor_service_release(&slot->lease))
    {
        return lh_bool_false;
    }
    slot->grant = lh_null;
    slot->token = 0;
    return lh_bool_true;
}

cnor_syscall_result_t
cnor_user_service_call(void *context, const cnor_syscall_request_t *request)
{
    cnor_user_service_t *table = context;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    if (!table || !table->slots || table->sealed || !request)
    {
        return result;
    }
    if (request->number == CNOR_USER_SERVICE_OPEN)
    {
        return request->second ? result : open_grant(table, request->first);
    }
    if (request->number != CNOR_USER_SERVICE_CLOSE && request->number != CNOR_USER_SERVICE_INVOKE &&
        request->number != CNOR_USER_SERVICE_WAIT)
    {
        result.status = CNOR_SYSCALL_UNSUPPORTED;
        return result;
    }
    cnor_user_service_slot_t *slot = slot_of(table, request->first);
    if (!slot)
    {
        return result;
    }
    if (request->number == CNOR_USER_SERVICE_CLOSE)
    {
        if (!request->second && close_slot(slot))
        {
            result.status = CNOR_SYSCALL_OK;
        }
        return result;
    }
    const void *provider = cnor_service_interface(&slot->lease);
    if (provider && request->number == CNOR_USER_SERVICE_WAIT)
    {
        if (!request->second && slot->grant->wait)
        {
            cnor_syscall_result_t waited = slot->grant->wait(slot->grant->context, provider);
            if (waited.action == CNOR_SYSCALL_RETURN ||
                (waited.action == CNOR_SYSCALL_BLOCK && waited.status == CNOR_SYSCALL_OK))
            {
                return waited;
            }
        }
        return result;
    }
    if (provider)
    {
        cnor_syscall_result_t invoked =
            slot->grant->invoke(slot->grant->context, provider, request->second);
        if (invoked.action == CNOR_SYSCALL_RETURN)
        {
            return invoked;
        }
    }
    return result;
}

lh_bool_t
cnor_user_service_close_all(cnor_user_service_t *table)
{
    if (!table || !table->slots)
    {
        return lh_bool_false;
    }
    table->sealed = lh_bool_true;
    lh_bool_t ok = lh_bool_true;
    for (lh_usize_t i = 0; i < table->capacity; ++i)
    {
        ok = close_slot(&table->slots[i]) && ok;
    }
    return ok;
}
