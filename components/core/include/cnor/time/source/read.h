/**
 * @file
 * @brief Monotonic logical tick source callback.
 */
#ifndef CNOR_TIME_SOURCE_READ_H
#define CNOR_TIME_SOURCE_READ_H

#include "lh/numeric/fixed/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Read delivered logical ticks from a live source.
 * Serialization is owned by the caller and provider.
 * @param[in,out] context Provider-owned state.
 * @param[out] ticks Writable count, unchanged on failure.
 * @return true on successful read, false if unavailable.
 */
typedef lh_bool_t (*cnor_time_read_fn_t)(void *context, lh_uint64_t *ticks);

#endif /* CNOR_TIME_SOURCE_READ_H */
