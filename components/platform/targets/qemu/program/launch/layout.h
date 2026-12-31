/**
 * @file
 * @brief Program paths of the native launch fixture, known to the kernel and the user side.
 */
#ifndef CNOR_QEMU_PROGRAM_LAUNCH_LAYOUT_H
#define CNOR_QEMU_PROGRAM_LAUNCH_LAYOUT_H

/**
 * @brief First program, started by the kernel; it has no permission to run itself.
 */
#ifndef CNOR_QEMU_LAUNCH_PARENT
#    define CNOR_QEMU_LAUNCH_PARENT "/parent/program"
#endif /* CNOR_QEMU_LAUNCH_PARENT */
/**
 * @brief Permitted program that checks its private image and exits.
 */
#ifndef CNOR_QEMU_LAUNCH_CHILD
#    define CNOR_QEMU_LAUNCH_CHILD "/child/program"
#endif /* CNOR_QEMU_LAUNCH_CHILD */
/**
 * @brief Permitted program that writes to its own code and is stopped for it.
 */
#ifndef CNOR_QEMU_LAUNCH_FAULT
#    define CNOR_QEMU_LAUNCH_FAULT "/fault/program"
#endif /* CNOR_QEMU_LAUNCH_FAULT */
/**
 * @brief Permitted program that outlives its parent.
 */
#ifndef CNOR_QEMU_LAUNCH_SLEEP
#    define CNOR_QEMU_LAUNCH_SLEEP "/sleep/program"
#endif /* CNOR_QEMU_LAUNCH_SLEEP */
/**
 * @brief Permitted file that is not an executable.
 */
#ifndef CNOR_QEMU_LAUNCH_BROKEN
#    define CNOR_QEMU_LAUNCH_BROKEN "/broken/program"
#endif /* CNOR_QEMU_LAUNCH_BROKEN */

#endif /* CNOR_QEMU_PROGRAM_LAUNCH_LAYOUT_H */
