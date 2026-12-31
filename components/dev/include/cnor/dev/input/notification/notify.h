/**
 * @file
 * @brief Notification delivered when input becomes readable.
 */
#ifndef CNOR_DEV_INPUT_NOTIFICATION_NOTIFY_H
#define CNOR_DEV_INPUT_NOTIFICATION_NOTIFY_H

/**
 * @brief Signal possible readability from a serialized provider boundary.
 * @param[in,out] context Borrowed subscriber state.
 */
typedef void (*cnor_dev_input_notify_fn_t)(void *context);

#endif /* CNOR_DEV_INPUT_NOTIFICATION_NOTIFY_H */
