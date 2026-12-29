/**
 * @file
 * @brief ARM native stackful task smoke test.
 */
#ifndef CNOR_VERSATILE_TASK_H
#define CNOR_VERSATILE_TASK_H
#include "cnor/memory/physical.h"

/**
 * @brief Run the common round-robin task probe on ARM native contexts.
 * @param[in,out] physical Initialized physical allocator.
 * @return true after both tasks complete in order and stacks are released.
 */
bool
cnor_versatile_task_test(cnor_physical_t *physical);
#endif
