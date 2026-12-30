/**
 * @file
 * @brief Nonconsuming input readiness query.
 */
#ifndef CNOR_INPUT_NOTIFICATION_READY_H
#define CNOR_INPUT_NOTIFICATION_READY_H

#include "cnor/types/boolean.h"

/**
 * @brief Query whether a transition or loss indication can be consumed.
 * @param[in,out] context Live serialized provider state.
 * @return true when readable, false when empty or inactive.
 */
typedef cnor_bool_t (*cnor_input_ready_fn_t)(void *context);

#endif /* CNOR_INPUT_NOTIFICATION_READY_H */
