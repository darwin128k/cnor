/**
 * @file
 * @brief Saturating event-budget accounting.
 */
#include "cnor/scheduler/quantum.h"

bool
cnor_quantum_init(cnor_quantum_t *quantum, uint32_t ticks)
{
    if (!quantum || !ticks)
    {
        return false;
    }
    quantum->ticks = ticks;
    quantum->remaining = ticks;
    return true;
}

void
cnor_quantum_reset(cnor_quantum_t *quantum)
{
    if (quantum)
    {
        quantum->remaining = quantum->ticks;
    }
}

bool
cnor_quantum_tick(cnor_quantum_t *quantum)
{
    if (!quantum || !quantum->remaining)
    {
        return false;
    }
    return --quantum->remaining == 0;
}
