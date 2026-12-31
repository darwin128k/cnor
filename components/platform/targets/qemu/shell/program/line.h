/**
 * @file
 * @brief Read edited lines from the console.
 */
#ifndef CNOR_QEMU_SHELL_PROGRAM_LINE_H
#define CNOR_QEMU_SHELL_PROGRAM_LINE_H

#include "lh/core/size.h"

/**
 * @brief Longest line in bytes, including the terminating zero.
 */
#ifndef CNOR_QEMU_SHELL_LINE_BYTES
#    define CNOR_QEMU_SHELL_LINE_BYTES 256u
#endif /* CNOR_QEMU_SHELL_LINE_BYTES */

/**
 * @brief Outcome of reading one line.
 */
enum cnor_qemu_shell_line
{
    /**
     * @brief The line is complete.
     */
    CNOR_QEMU_SHELL_LINE_READY = 0,
    /**
     * @brief The line was longer than its storage.
     */
    CNOR_QEMU_SHELL_LINE_LONG,
    /**
     * @brief Some bytes of the line never arrived.
     */
    CNOR_QEMU_SHELL_LINE_LOST,
    /**
     * @brief The console cannot be read.
     */
    CNOR_QEMU_SHELL_LINE_CLOSED
};
/**
 * @brief Alias for the outcome of reading one line.
 */
typedef enum cnor_qemu_shell_line cnor_qemu_shell_line_t;

/**
 * @brief Echo typed characters and collect them until the end of the line.
 * @param[out] line Storage of CNOR_QEMU_SHELL_LINE_BYTES, always terminated.
 * @return Outcome; only a READY line may be executed.
 *
 * Backspace removes the last character. Control characters and the sequences of
 * cursor keys are ignored. The program sleeps while nothing arrives.
 */
cnor_qemu_shell_line_t
cnor_qemu_shell_line_read(char *line);

#endif /* CNOR_QEMU_SHELL_PROGRAM_LINE_H */
