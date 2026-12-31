/**
 * @file
 * @brief Callback for consuming a normalized device input event.
 */
#ifndef CNOR_DEV_INPUT_SOURCE_POLL_H
#define CNOR_DEV_INPUT_SOURCE_POLL_H

#include "cnor/dev/input/event.h"
#include "cnor/dev/input/status.h"

/**
 * @brief Read one event without blocking; serialize calls to the provider.
 * @param[in,out] context Live provider-owned state.
 * @param[out] event Writable event, unchanged unless delivered.
 * @return Event, empty, lost or invalid status.
 */
typedef cnor_dev_input_status_t (*cnor_dev_input_source_poll_fn_t)(void *context,
                                                                   cnor_dev_input_event_t *event);

#endif /* CNOR_DEV_INPUT_SOURCE_POLL_H */
