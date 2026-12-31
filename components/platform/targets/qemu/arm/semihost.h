/**
 * @file
 * @brief QEMU-only semihosting diagnostics and process exit.
 */
#ifndef CNOR_QEMU_ARM_SEMIHOST_H
#define CNOR_QEMU_ARM_SEMIHOST_H

#include "lh/core/numeric/fixed/types.h"

/**
 * @brief End the virtual ARM smoke test using semihosting.
 * @param[in] status Zero for success, nonzero for failure.
 */
void
cnor_arm_semihost_exit(lh_u32_t status);

/**
 * @brief Print a NUL-terminated diagnostic through QEMU semihosting.
 * @param[in] message Borrowed NUL-terminated text.
 */
void
cnor_arm_semihost_write(const char *message);

#endif /* CNOR_QEMU_ARM_SEMIHOST_H */
