/**
 * @file
 * @brief Command line of a guest through semihosting.
 */
#ifndef CNOR_QEMU_ARM_SEMIHOST_COMMAND_H
#define CNOR_QEMU_ARM_SEMIHOST_COMMAND_H

#include "lh/core/bool.h"
#include "lh/core/size.h"

/**
 * @brief Copy the words given to QEMU as `-semihosting-config arg=`.
 * @param[out] line Receives the text with its final zero byte, valid only on success.
 * @param[in] bytes Size of @p line.
 * @return Whether the text fits. Without any words it is empty.
 */
lh_bool_t
cnor_arm_semihost_command(char *line, lh_usize_t bytes);

#endif /* CNOR_QEMU_ARM_SEMIHOST_COMMAND_H */
