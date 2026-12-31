/**
 * @file
 * @brief Unprivileged program that runs other programs.
 */
#ifndef CNOR_QEMU_PROGRAM_LAUNCH_APP_H
#define CNOR_QEMU_PROGRAM_LAUNCH_APP_H

#include "lh/core/bool.h"

/**
 * @brief Run permitted programs one after another and check how each of them ends.
 * @return true when every result is as expected; one child is left running.
 */
lh_bool_t
cnor_qemu_program_launch_app(void);

#endif /* CNOR_QEMU_PROGRAM_LAUNCH_APP_H */
