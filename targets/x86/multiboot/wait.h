/**
 * @file
 * @brief Native event wait and IRQ wake integration test.
 */
#ifndef CNOR_QEMU_WAIT_H
#define CNOR_QEMU_WAIT_H
#include "cnor/memory/physical.h"

/**
 * @brief Verify sticky, peer-signaled and IRQ-signaled task waits.
 * @param[in,out] physical Initialized allocator with at least two free pages.
 * @return true after both tasks finish and the idle CPU is woken by an IRQ.
 *
 * Requires the active timer IRQ module and masked interrupts on entry.
 */
bool
cnor_qemu_wait_test(cnor_physical_t *physical);
#endif
