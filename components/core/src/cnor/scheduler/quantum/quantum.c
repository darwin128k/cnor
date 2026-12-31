/**
 * @file
 * @brief Saturating event-budget accounting.
 */
#include "cnor/scheduler/quantum.h"
#include "lh/numeric/fixed/types.h"
#include "lh/types/boolean.h"

lh_bool_t
cnor_quantum_init(cnor_quantum_t *quantum, lh_uint32_t ticks)
{
    if (!quantum || !ticks)
    {
        return LH_FALSE;
    }
    quantum->ticks = ticks;
    quantum->remaining = ticks;
    return LH_TRUE;
}

void
cnor_quantum_reset(cnor_quantum_t *quantum)
{
    if (quantum)
    {
        quantum->remaining = quantum->ticks;
    }
}

lh_bool_t
cnor_quantum_tick(cnor_quantum_t *quantum)
{
    if (!quantum || !quantum->remaining)
    {
        return LH_FALSE;
    }
    return --quantum->remaining == 0;
}
