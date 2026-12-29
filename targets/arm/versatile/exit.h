/**
 * @file
 * @brief QEMU-only semihosting process exit.
 */
#ifndef CNOR_VERSATILE_EXIT_H
#define CNOR_VERSATILE_EXIT_H
#include <stdint.h>

/**
 * @brief End the virtual ARM smoke test using semihosting.
 * @param[in] status Zero for success, nonzero for failure.
 */
void
cnor_arm_semihost_exit(uint32_t status);
#endif
