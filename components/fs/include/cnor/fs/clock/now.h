/**
 * @file
 * @brief Callback that reads the current date and time.
 */
#ifndef CNOR_FS_CLOCK_NOW_H
#define CNOR_FS_CLOCK_NOW_H

#include "lh/core/bool.h"
#include "lh/core/datetime.h"

/**
 * @brief Read the current date and time of day.
 * @param[in,out] context Live serialized clock state.
 * @param[out] now Complete valid date and time; unchanged on failure.
 * @return true if the clock runs and its time is known.
 */
typedef lh_bool_t (*cnor_fs_clock_now_fn_t)(void *context, lh_datetime_t *now);

#endif /* CNOR_FS_CLOCK_NOW_H */
