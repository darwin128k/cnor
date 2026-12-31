/**
 * @file
 * @brief Nonconsuming input readiness query.
 */
#ifndef CNOR_DEV_INPUT_NOTIFICATION_READY_H
#define CNOR_DEV_INPUT_NOTIFICATION_READY_H

#include "lh/core/bool.h"

/**
 * @brief Query whether a transition or loss indication can be consumed.
 * @param[in,out] context Live serialized provider state.
 * @return true when readable, false when empty or inactive.
 */
typedef lh_bool_t (*cnor_dev_input_ready_fn_t)(void *context);

#endif /* CNOR_DEV_INPUT_NOTIFICATION_READY_H */
