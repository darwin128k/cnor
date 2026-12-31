/**
 * @file
 * @brief Exclusive subscription operations for an input provider.
 */
#ifndef CNOR_INPUT_NOTIFICATION_SUBSCRIPTION_H
#define CNOR_INPUT_NOTIFICATION_SUBSCRIPTION_H

#include "cnor/input/notification/notify.h"
#include "cnor/types/boolean.h"

/**
 * @brief Install or remove the exact notification binding, with delivery masked.
 * @param[in,out] context Live serialized provider context.
 * @param[in] notify Required subscriber callback.
 * @param[in,out] subscriber Borrowed subscriber state.
 * @return true when the requested transition succeeds.
 */
typedef cnor_bool_t (*cnor_input_subscription_fn_t)(void *context, cnor_input_notify_fn_t notify,
                                                    void *subscriber);

#endif /* CNOR_INPUT_NOTIFICATION_SUBSCRIPTION_H */
