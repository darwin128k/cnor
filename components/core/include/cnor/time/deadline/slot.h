/**
 * @file
 * @brief Caller-owned one-shot deadline slot.
 */
#ifndef CNOR_TIME_DEADLINE_SLOT_H
#define CNOR_TIME_DEADLINE_SLOT_H

#include "cnor/time/deadline/handler.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief One active or empty deadline registration.
 */
struct cnor_deadline_slot
{
    /**
     * @brief Absolute expiration tick.
     */
    lh_u64_t due;
    /**
     * @brief Required callback while active; NULL marks an empty slot.
     */
    cnor_deadline_handler_fn_t handler;
    /**
     * @brief Borrowed callback context.
     */
    void *context;
};
/**
 * @brief Alias for one deadline slot.
 */
typedef struct cnor_deadline_slot cnor_deadline_slot_t;

#endif /* CNOR_TIME_DEADLINE_SLOT_H */
