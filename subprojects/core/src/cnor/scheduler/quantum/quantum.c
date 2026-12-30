/**
 * @file
 * @brief Saturating event-budget accounting.
 */
#include "cnor/scheduler/quantum.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_quantum_init(cnor_quantum_t *quantum, cnor_uint32_t ticks)
{
    if (!quantum || !ticks)
    {
        return CNOR_FALSE;
    }
    quantum->ticks = ticks;
    quantum->remaining = ticks;
    return CNOR_TRUE;
}

void
cnor_quantum_reset(cnor_quantum_t *quantum)
{
    if (quantum)
    {
        quantum->remaining = quantum->ticks;
    }
}

cnor_bool_t
cnor_quantum_tick(cnor_quantum_t *quantum)
{
    if (!quantum || !quantum->remaining)
    {
        return CNOR_FALSE;
    }
    return --quantum->remaining == 0;
}
