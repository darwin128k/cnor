/**
 * @file
 * @brief Turn the seconds of a PL031 into a date and a time of day.
 */
#include "adapters/hardware/arm/pl031/pl031.h"
#include "adapters/hardware/arm/pl031/register.h"
#include "adapters/hardware/mmio.h"
#include "cnor/fs/clock/seconds.h"
#include "lh/core/datetime.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_pl031_now(void *context, lh_datetime_t *now)
{
    const cnor_pl031_t *clock = context;
    if (!clock || !clock->base || !now ||
        !(cnor_mmio_read32(clock->base + CNOR_PL031_CONTROL) & CNOR_PL031_RUNNING))
    {
        return lh_bool_false;
    }
    return cnor_fs_clock_seconds(cnor_mmio_read32(clock->base + CNOR_PL031_DATA), now);
}
