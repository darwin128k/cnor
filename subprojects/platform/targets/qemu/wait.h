/**
 * @file
 * @brief Common sticky event, peer wake and idle IRQ notification probe.
 */
#ifndef CNOR_QEMU_WAIT_PROBE_H
#define CNOR_QEMU_WAIT_PROBE_H

#include "targets/qemu/runtime.h"
#include "cnor/types/boolean.h"

/**
 * @brief First task stack-local verification pattern.
 */
#ifndef CNOR_QEMU_WAIT_PATTERN_FIRST
#    define CNOR_QEMU_WAIT_PATTERN_FIRST 0xC0DEC0DEu

#endif /* CNOR_QEMU_WAIT_PATTERN_FIRST */

/**
 * @brief Second task stack-local verification pattern.
 */
#ifndef CNOR_QEMU_WAIT_PATTERN_SECOND
#    define CNOR_QEMU_WAIT_PATTERN_SECOND 0x53A9F18Bu

#endif /* CNOR_QEMU_WAIT_PATTERN_SECOND */

/**
 * @brief Bound the number of idle returns while waiting for one IRQ notification.
 */
#ifndef CNOR_QEMU_WAIT_MAX_IDLE
#    define CNOR_QEMU_WAIT_MAX_IDLE 32u

#endif /* CNOR_QEMU_WAIT_MAX_IDLE */

/**
 * @brief Run identical event wait and idle wake tests on the selected runtime.
 * @param[in,out] physical Initialized allocator of identity-accessible stacks.
 * @param[in] runtime Borrowed common runtime binding.
 * @return true after both tasks complete and a real IRQ wakes the idle scheduler.
 */
cnor_bool_t
cnor_qemu_wait_probe(cnor_physical_t *physical, const cnor_qemu_runtime_t *runtime);

#endif /* CNOR_QEMU_WAIT_PROBE_H */
