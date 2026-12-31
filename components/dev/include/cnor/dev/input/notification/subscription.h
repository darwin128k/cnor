/**
 * @file
 * @brief Exclusive subscription operations for an input provider.
 */
#ifndef CNOR_DEV_INPUT_NOTIFICATION_SUBSCRIPTION_H
#define CNOR_DEV_INPUT_NOTIFICATION_SUBSCRIPTION_H

#include "cnor/dev/input/notification/notify.h"
#include "lh/core/bool.h"

/**
 * @brief Install or remove the exact notification binding, with delivery masked.
 * @param[in,out] context Live serialized provider context.
 * @param[in] notify Required subscriber callback.
 * @param[in,out] subscriber Borrowed subscriber state.
 * @return true when the requested transition succeeds.
 */
typedef lh_bool_t (*cnor_dev_input_subscription_fn_t)(void *context,
                                                      cnor_dev_input_notify_fn_t notify,
                                                      void *subscriber);

#endif /* CNOR_DEV_INPUT_NOTIFICATION_SUBSCRIPTION_H */
