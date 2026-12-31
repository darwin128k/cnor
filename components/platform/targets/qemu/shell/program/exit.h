/**
 * @file
 * @brief End of a user program.
 */
#ifndef CNOR_QEMU_SHELL_PROGRAM_EXIT_H
#define CNOR_QEMU_SHELL_PROGRAM_EXIT_H

#include "lh/core/numeric/fixed/types.h"

/**
 * @brief End the calling program; does not return.
 * @param[in] code Exit code for the one who started it.
 */
void
cnor_qemu_shell_exit(lh_u32_t code);

#endif /* CNOR_QEMU_SHELL_PROGRAM_EXIT_H */
