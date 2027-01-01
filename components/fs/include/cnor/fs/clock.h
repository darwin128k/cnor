/**
 * @file
 * @brief Optional source of the dates that a filesystem stores.
 */
#ifndef CNOR_FS_CLOCK_H
#define CNOR_FS_CLOCK_H

#include "cnor/fs/clock/now.h"

/**
 * @brief Borrowed clock, independent of its hardware.
 * The contract knows no time zone: the time is stored as the clock shows it.
 */
struct cnor_fs_clock
{
    /**
     * @brief Required callback that reads the clock.
     */
    cnor_fs_clock_now_fn_t now;
    /**
     * @brief Opaque clock state, passed to the callback.
     */
    void *context;
};
/**
 * @brief Alias for a source of dates.
 */
typedef struct cnor_fs_clock cnor_fs_clock_t;

#endif /* CNOR_FS_CLOCK_H */
