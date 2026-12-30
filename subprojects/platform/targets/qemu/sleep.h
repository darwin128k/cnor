/**
 * @file
 * @brief Common deadline and timed sleep probe.
 */
#ifndef CNOR_QEMU_SLEEP_PROBE_H
#define CNOR_QEMU_SLEEP_PROBE_H

#include "targets/qemu/runtime.h"
#include "cnor/types/boolean.h"

/**
 * @brief Short task sleep measured in actual timer notifications.
 */
#ifndef CNOR_QEMU_SLEEP_SHORT
#    define CNOR_QEMU_SLEEP_SHORT 4u

#endif /* CNOR_QEMU_SLEEP_SHORT */

/**
 * @brief Longer task sleep measured in actual timer notifications.
 */
#ifndef CNOR_QEMU_SLEEP_LONG
#    define CNOR_QEMU_SLEEP_LONG 8u

#endif /* CNOR_QEMU_SLEEP_LONG */

/**
 * @brief Bound the number of scheduling and idle-wait decisions.
 */
#ifndef CNOR_QEMU_SLEEP_MAX_STEPS
#    define CNOR_QEMU_SLEEP_MAX_STEPS 128u

#endif /* CNOR_QEMU_SLEEP_MAX_STEPS */

/**
 * @brief Run identical timed sleep tests using the selected native idle boundary.
 * @param[in,out] physical Initialized allocator of identity-accessible stacks.
 * @param[in] runtime Borrowed common runtime binding.
 * @return true when both tasks finish at their requested deadlines.
 */
cnor_bool_t
cnor_qemu_sleep_probe(cnor_physical_t *physical, const cnor_qemu_runtime_t *runtime);

#endif /* CNOR_QEMU_SLEEP_PROBE_H */
