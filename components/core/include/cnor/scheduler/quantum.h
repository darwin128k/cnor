/**
 * @file
 * @brief Independent time-slice accounting, without scheduling or IRQ dependencies.
 */
#ifndef CNOR_SCHEDULER_QUANTUM_H
#define CNOR_SCHEDULER_QUANTUM_H

#include "cnor/scheduler/quantum/state.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize a time slice with a nonzero event budget.
 * @param[out] quantum Writable time-slice state.
 * @param[in] ticks Number of actual timer notifications per slice.
 * @return true on valid input, false otherwise.
 */
cnor_bool_t
cnor_quantum_init(cnor_quantum_t *quantum, cnor_uint32_t ticks);

/**
 * @brief Start a fresh slice.
 * @param[in,out] quantum Initialized state, serialized by caller.
 */
void
cnor_quantum_reset(cnor_quantum_t *quantum);

/**
 * @brief Account for one actual timer notification.
 * @param[in,out] quantum Initialized state, serialized by caller.
 * @return true once when the budget reaches zero; otherwise false.
 *
 * The expired counter stays at zero until explicitly reset.
 * The caller decides when and how to switch contexts.
 */
cnor_bool_t
cnor_quantum_tick(cnor_quantum_t *quantum);

#endif /* CNOR_SCHEDULER_QUANTUM_H */
