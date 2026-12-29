/**
 * @file
 * @brief ARM interrupt-driven native task demonstration.
 */
#ifndef CNOR_VERSATILE_PREEMPT_H
#define CNOR_VERSATILE_PREEMPT_H
#include "cnor/memory/physical.h"

/**
 * @brief Run the same non-yielding task probe with ARM IRQ frame suspension.
 * @param[in,out] physical Initialized physical allocator.
 * @return true if real timer preemption permits both tasks to complete.
 */
bool
cnor_versatile_preempt_test(cnor_physical_t *physical);
#endif
