/**
 * @file
 * @brief QEMU timer-driven native task demonstration.
 */
#ifndef CNOR_QEMU_PREEMPT_H
#define CNOR_QEMU_PREEMPT_H
#include "cnor/memory/physical.h"

/**
 * @brief Run mutually dependent tasks that never invoke yield.
 * @param[in,out] physical Initialized physical allocator.
 * @return true when real IRQ preemption allows both tasks to finish.
 *
 * Requires the active timer IRQ module, masked interrupts on entry, and
 * the flat paging-disabled target address space.
 */
bool
cnor_qemu_preempt_test(cnor_physical_t *physical);
#endif
