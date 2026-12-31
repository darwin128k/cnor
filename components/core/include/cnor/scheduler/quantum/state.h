/**
 * @file
 * @brief Caller-owned scheduling time-slice counter.
 */
#ifndef CNOR_SCHEDULER_QUANTUM_STATE_H
#define CNOR_SCHEDULER_QUANTUM_STATE_H

#include "cnor/types/numeric.h"

/**
 * @brief One discrete budget measured in delivered timer events.
 */
struct cnor_quantum
{
    /**
     * @brief Configured nonzero budget in timer events.
     */
    cnor_uint32_t ticks;
    /**
     * @brief Events remaining before the next expiration.
     */
    cnor_uint32_t remaining;
};
/**
 * @brief Alias for time-slice state.
 */
typedef struct cnor_quantum cnor_quantum_t;

#endif /* CNOR_SCHEDULER_QUANTUM_STATE_H */
