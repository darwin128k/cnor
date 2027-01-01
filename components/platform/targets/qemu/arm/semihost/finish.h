/**
 * @file
 * @brief End of a test run through semihosting.
 */
#ifndef CNOR_QEMU_ARM_SEMIHOST_FINISH_H
#define CNOR_QEMU_ARM_SEMIHOST_FINISH_H

#include "lh/core/bool.h"

/**
 * @brief End QEMU with zero for success and one for failure.
 * @param[in] context Unused.
 * @param[in] passed Result of the run.
 */
void
cnor_arm_semihost_finish(void *context, lh_bool_t passed);

#endif /* CNOR_QEMU_ARM_SEMIHOST_FINISH_H */
