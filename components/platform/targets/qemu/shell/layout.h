/**
 * @file
 * @brief Paths and exit codes known to the kernel and the user side of the shell.
 */
#ifndef CNOR_QEMU_SHELL_LAYOUT_H
#define CNOR_QEMU_SHELL_LAYOUT_H

/**
 * @brief Mount name of the volume in the kernel image.
 */
#ifndef CNOR_QEMU_SHELL_MOUNT
#    define CNOR_QEMU_SHELL_MOUNT "boot"
#endif /* CNOR_QEMU_SHELL_MOUNT */
/**
 * @brief Directory listed when no other one is given.
 */
#ifndef CNOR_QEMU_SHELL_ROOT
#    define CNOR_QEMU_SHELL_ROOT "/" CNOR_QEMU_SHELL_MOUNT
#endif /* CNOR_QEMU_SHELL_ROOT */
/**
 * @brief Exit code of a program that did its work.
 */
#ifndef CNOR_QEMU_SHELL_SUCCESS
#    define CNOR_QEMU_SHELL_SUCCESS 0u
#endif /* CNOR_QEMU_SHELL_SUCCESS */
/**
 * @brief Exit code of a program that could not do its work.
 */
#ifndef CNOR_QEMU_SHELL_FAILURE
#    define CNOR_QEMU_SHELL_FAILURE 1u
#endif /* CNOR_QEMU_SHELL_FAILURE */

#endif /* CNOR_QEMU_SHELL_LAYOUT_H */
