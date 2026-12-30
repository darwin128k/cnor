/**
 * @file
 * @brief Callback for consuming a normalized device input event.
 */
#ifndef CNOR_INPUT_SOURCE_POLL_H
#define CNOR_INPUT_SOURCE_POLL_H

#include "cnor/input/event.h"
#include "cnor/input/status.h"

/**
 * @brief Read one event without blocking; serialize calls to the provider.
 * @param[in,out] context Live provider-owned state.
 * @param[out] event Writable event, unchanged unless delivered.
 * @return Event, empty, lost or invalid status.
 */
typedef cnor_input_status_t (*cnor_input_source_poll_fn_t)(void *context,
                                                           cnor_input_event_t *event);

#endif /* CNOR_INPUT_SOURCE_POLL_H */
