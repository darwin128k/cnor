/**
 * @file
 * @brief PL031 real-time clock that counts seconds.
 */
#ifndef CNOR_ARM_PL031_H
#define CNOR_ARM_PL031_H

#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/datetime.h"

/**
 * @brief One memory-mapped clock.
 */
struct cnor_pl031
{
    /**
     * @brief Native register base address.
     */
    lh_uaddr_t base;
};
/**
 * @brief Alias for one memory-mapped clock.
 */
typedef struct cnor_pl031 cnor_pl031_t;

/**
 * @brief Read the clock; suitable as the callback of cnor_fs_clock_t.
 * The clock is only read, never set. Its unsigned counter reaches the year 2106.
 * @param[in] context Clock of type cnor_pl031_t.
 * @param[out] now Valid date and time as the clock shows it; unchanged on failure.
 * @return false for missing state or a clock that does not run.
 */
lh_bool_t
cnor_pl031_now(void *context, lh_datetime_t *now);

#endif /* CNOR_ARM_PL031_H */
