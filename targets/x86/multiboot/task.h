/**
 * @file
 * @brief Two-task stackful scheduling integration test.
 */
#ifndef CNOR_QEMU_TASK_H
#define CNOR_QEMU_TASK_H
#include "cnor/memory/physical.h"

/**
 * @brief Schedule two independent stacks allocated from physical memory.
 * @param[in,out] physical Initialized allocator with at least two free pages.
 * @return true when both tasks finish in round-robin order and stacks are released.
 *
 * Requires paging disabled and masked interrupts on the current CPU.
 */
bool
cnor_qemu_task_test(cnor_physical_t *physical);
#endif
