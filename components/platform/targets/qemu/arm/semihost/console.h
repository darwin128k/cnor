/**
 * @file
 * @brief Console writer over semihosting, for a board without another output.
 */
#ifndef CNOR_QEMU_ARM_SEMIHOST_CONSOLE_H
#define CNOR_QEMU_ARM_SEMIHOST_CONSOLE_H

#include "lh/core/bool.h"
#include "lh/core/size.h"

/**
 * @brief Write text of a known length. It fits the writer contract of core.
 * @param[in] context Unused.
 * @param[in] text Borrowed text without zero bytes.
 * @param[in] bytes Length of the text.
 * @return Always true, the emulator reports no failure.
 */
lh_bool_t
cnor_arm_semihost_console_write(void *context, const char *text, lh_usize_t bytes);

#endif /* CNOR_QEMU_ARM_SEMIHOST_CONSOLE_H */
