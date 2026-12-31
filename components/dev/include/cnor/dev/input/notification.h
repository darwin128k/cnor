/**
 * @file
 * @brief Optional readiness contract independent of scheduler and hardware.
 */
#ifndef CNOR_DEV_INPUT_NOTIFICATION_H
#define CNOR_DEV_INPUT_NOTIFICATION_H

#include "cnor/dev/input/source.h"
#include "cnor/dev/input/notification/ready.h"
#include "cnor/dev/input/notification/subscription.h"

/**
 * @brief Optional native input readiness capability identity.
 */
#ifndef CNOR_DEV_INPUT_NOTIFICATION_CONTRACT
#    define CNOR_DEV_INPUT_NOTIFICATION_CONTRACT "cnor.input.notification"
#endif /* CNOR_DEV_INPUT_NOTIFICATION_CONTRACT */
/**
 * @brief Native readiness capability version.
 */
#ifndef CNOR_DEV_INPUT_NOTIFICATION_VERSION
#    define CNOR_DEV_INPUT_NOTIFICATION_VERSION 1u
#endif /* CNOR_DEV_INPUT_NOTIFICATION_VERSION */

/**
 * @brief Separate exclusive readiness interface for the given input source.
 * The provider may notify spuriously. Consumers recheck readiness.
 * Caller serializes readiness, subscription and queue access against IRQs.
 */
struct cnor_dev_input_notification
{
    /**
     * @brief Exact source interface whose events become readable.
     */
    const cnor_dev_input_source_t *source;
    /**
     * @brief Nonconsuming readiness query.
     */
    cnor_dev_input_ready_fn_t ready;
    /**
     * @brief Install one exclusive notification binding.
     */
    cnor_dev_input_subscription_fn_t attach;
    /**
     * @brief Remove only the matching binding before its storage is freed.
     */
    cnor_dev_input_subscription_fn_t detach;
    /**
     * @brief Provider-owned state.
     */
    void *context;
};
/**
 * @brief Alias for one native readiness capability.
 */
typedef struct cnor_dev_input_notification cnor_dev_input_notification_t;

#endif /* CNOR_DEV_INPUT_NOTIFICATION_H */
