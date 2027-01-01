/**
 * @file
 * @brief Text output of the user programs.
 */
#ifndef CNOR_QEMU_SHELL_PROGRAM_PRINT_H
#define CNOR_QEMU_SHELL_PROGRAM_PRINT_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Print bytes through as many console calls as needed.
 * @param[in] data Readable bytes.
 * @param[in] size Number of bytes.
 *
 * A console that refuses the output ends the attempt: nobody could read a message.
 */
void
cnor_qemu_shell_print_bytes(const char *data, lh_usize_t size);

/**
 * @brief Print a terminated text.
 * @param[in] text Readable text.
 */
void
cnor_qemu_shell_print(const char *text);

/**
 * @brief Print a number in decimal without a leading zero.
 * @param[in] value Number.
 */
void
cnor_qemu_shell_print_number(lh_u32_t value);

/**
 * @brief Print a number of at most two digits with a leading zero.
 * @param[in] value Number below 100.
 */
void
cnor_qemu_shell_print_pair(lh_u32_t value);

#endif /* CNOR_QEMU_SHELL_PROGRAM_PRINT_H */
