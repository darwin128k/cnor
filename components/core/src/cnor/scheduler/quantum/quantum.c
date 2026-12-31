/**
 * @file
 * @brief Saturating event-budget accounting.
 */
#include "cnor/scheduler/quantum.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_quantum_init(cnor_quantum_t *quantum, lh_u32_t ticks)
{
    if (!quantum || !ticks)
    {
        return lh_bool_false;
    }
    quantum->ticks = ticks;
    quantum->remaining = ticks;
    return lh_bool_true;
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
        return lh_bool_false;
    }
    return --quantum->remaining == 0;
}
