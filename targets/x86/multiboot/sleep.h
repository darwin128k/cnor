/**
 * @file
 * @brief Two timed task sleeps driven by real timer interrupts.
 */
#ifndef CNOR_QEMU_SLEEP_H
#define CNOR_QEMU_SLEEP_H
#include "cnor/memory/physical.h"

/**
 * @brief Verify distinct sleep deadlines while the idle CPU waits for IRQs.
 * @param[in,out] physical Initialized allocator with at least two free pages.
 * @return true when both tasks finish at or after their requested deadlines.
 *
 * Requires active timer delivery and masked interrupts on entry.
 */
bool
cnor_qemu_sleep_test(cnor_physical_t *physical);
#endif
