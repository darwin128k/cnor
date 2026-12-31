/**
 * @file
 * @brief Optional readiness contract independent of scheduler and hardware.
 */
#ifndef CNOR_INPUT_NOTIFICATION_H
#define CNOR_INPUT_NOTIFICATION_H

#include "cnor/input/source.h"
#include "cnor/input/notification/ready.h"
#include "cnor/input/notification/subscription.h"

/**
 * @brief Optional native input readiness capability identity.
 */
#ifndef CNOR_INPUT_NOTIFICATION_CONTRACT
#    define CNOR_INPUT_NOTIFICATION_CONTRACT "cnor.input.notification"

#endif /* CNOR_INPUT_NOTIFICATION_CONTRACT */
/**
 * @brief Native readiness capability version.
 */
#ifndef CNOR_INPUT_NOTIFICATION_VERSION
#    define CNOR_INPUT_NOTIFICATION_VERSION 1u

#endif /* CNOR_INPUT_NOTIFICATION_VERSION */

/**
 * @brief Separate exclusive readiness interface for the given input source.
 * The provider may notify spuriously. Consumers recheck readiness.
 * Caller serializes readiness, subscription and queue access against IRQs.
 */
struct cnor_input_notification
{
    /**
     * @brief Exact source interface whose events become readable.
     */
    const cnor_input_source_t *source;
    /**
     * @brief Nonconsuming readiness query.
     */
    cnor_input_ready_fn_t ready;
    /**
     * @brief Install one exclusive notification binding.
     */
    cnor_input_subscription_fn_t attach;
    /**
     * @brief Remove only the matching binding before its storage is freed.
     */
    cnor_input_subscription_fn_t detach;
    /**
     * @brief Provider-owned state.
     */
    void *context;
};
/**
 * @brief Alias for one native readiness capability.
 */
typedef struct cnor_input_notification cnor_input_notification_t;

#endif /* CNOR_INPUT_NOTIFICATION_H */
