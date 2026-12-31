/**
 * @file
 * @brief Stable per-handle storage, private to the descriptor mechanism.
 */
#ifndef CNOR_USER_SERVICE_SLOT_H
#define CNOR_USER_SERVICE_SLOT_H

#include "cnor/user/service/grant.h"
#include "cnor/service/lease.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief One active descriptor and its pinned capability.
 */
struct cnor_user_service_slot
{
    /**
     * @brief Nonzero opaque token, zero when free.
     */
    lh_u32_t token;
    /**
     * @brief Borrowed immutable operation policy.
     */
    const cnor_user_service_grant_t *grant;
    /**
     * @brief Stable intrusive capability lease, never copied.
     */
    cnor_service_lease_t lease;
};
/**
 * @brief Alias for one descriptor slot.
 */
typedef struct cnor_user_service_slot cnor_user_service_slot_t;

#endif /* CNOR_USER_SERVICE_SLOT_H */
