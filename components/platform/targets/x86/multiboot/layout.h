/**
 * @file
 * @brief QEMU PC smoke-test configuration, not portable kernel constants.
 */
#ifndef CNOR_QEMU_LAYOUT_H
#define CNOR_QEMU_LAYOUT_H

#include "targets/qemu/memory/layout.h"

/**
 * @brief PC COM1 I/O address.
 */
#ifndef CNOR_QEMU_UART_PORT
#    define CNOR_QEMU_UART_PORT 0x3F8u
#endif /* CNOR_QEMU_UART_PORT */

/**
 * @brief QEMU isa-debug-exit device I/O address.
 */
#ifndef CNOR_QEMU_EXIT_PORT
#    define CNOR_QEMU_EXIT_PORT 0xF4u
#endif /* CNOR_QEMU_EXIT_PORT */

/**
 * @brief Success value written to the QEMU exit device.
 */
#ifndef CNOR_QEMU_EXIT_SUCCESS
#    define CNOR_QEMU_EXIT_SUCCESS 0x10u
#endif /* CNOR_QEMU_EXIT_SUCCESS */

/**
 * @brief Failure value written to the QEMU exit device.
 */
#ifndef CNOR_QEMU_EXIT_FAILURE
#    define CNOR_QEMU_EXIT_FAILURE 0x11u
#endif /* CNOR_QEMU_EXIT_FAILURE */

/**
 * @brief Maximum normalized memory regions in the smoke test.
 */
#ifndef CNOR_QEMU_MEMORY_CAPACITY
#    define CNOR_QEMU_MEMORY_CAPACITY 64u
#endif /* CNOR_QEMU_MEMORY_CAPACITY */

/**
 * @brief Identifier of the optional diagnostic module.
 */
#ifndef CNOR_QEMU_REPORT_MODULE
#    define CNOR_QEMU_REPORT_MODULE 1u
#endif /* CNOR_QEMU_REPORT_MODULE */
/**
 * @brief Output emitted only by successful kernel module initialization.
 */
#ifndef CNOR_QEMU_ENTRY_MESSAGE
#    define CNOR_QEMU_ENTRY_MESSAGE "CNOR: kernel entry OK\n"
#endif /* CNOR_QEMU_ENTRY_MESSAGE */

/**
 * @brief Module identifier for the optional timer experiment.
 */
#ifndef CNOR_QEMU_CLOCK_MODULE
#    define CNOR_QEMU_CLOCK_MODULE 2u
#endif /* CNOR_QEMU_CLOCK_MODULE */

/**
 * @brief Requested demonstration timer frequency in hertz.
 */
#ifndef CNOR_QEMU_CLOCK_HZ
#    define CNOR_QEMU_CLOCK_HZ 100u
#endif /* CNOR_QEMU_CLOCK_HZ */

/**
 * @brief Number of real delivered notifications required for success.
 */
#ifndef CNOR_QEMU_CLOCK_TICKS
#    define CNOR_QEMU_CLOCK_TICKS 3u
#endif /* CNOR_QEMU_CLOCK_TICKS */

/**
 * @brief Output emitted only after the hardware timer experiment succeeds.
 */
#ifndef CNOR_QEMU_CLOCK_MESSAGE
#    define CNOR_QEMU_CLOCK_MESSAGE "CNOR: timer IRQ OK\n"
#endif /* CNOR_QEMU_CLOCK_MESSAGE */

/**
 * @brief First address of the QEMU page arena, excluding conventional low RAM.
 */
#ifndef CNOR_QEMU_PHYSICAL_BASE
#    define CNOR_QEMU_PHYSICAL_BASE 0x100000u
#endif /* CNOR_QEMU_PHYSICAL_BASE */

/**
 * @brief Exclusive address limit of the demonstration arena (64 MiB).
 */
#ifndef CNOR_QEMU_PHYSICAL_LIMIT
#    define CNOR_QEMU_PHYSICAL_LIMIT 0x4000000u
#endif /* CNOR_QEMU_PHYSICAL_LIMIT */

/**
 * @brief Physical page size used by this target in bytes.
 */
#ifndef CNOR_QEMU_PAGE_SIZE
#    define CNOR_QEMU_PAGE_SIZE 4096u
#endif /* CNOR_QEMU_PAGE_SIZE */

/**
 * @brief Number of page slots covering the bounded QEMU arena.
 */
#ifndef CNOR_QEMU_PAGE_COUNT
#    define CNOR_QEMU_PAGE_COUNT                                                                   \
        ((CNOR_QEMU_PHYSICAL_LIMIT - CNOR_QEMU_PHYSICAL_BASE) / CNOR_QEMU_PAGE_SIZE)

#endif /* CNOR_QEMU_PAGE_COUNT */

/**
 * @brief Message emitted only after the physical RAM probe succeeds.
 */
#ifndef CNOR_QEMU_MEMORY_MESSAGE
#    define CNOR_QEMU_MEMORY_MESSAGE "CNOR: physical memory OK\n"
#endif /* CNOR_QEMU_MEMORY_MESSAGE */

/**
 * @brief Output emitted only after hardware address translation succeeds.
 */
#ifndef CNOR_QEMU_VIRTUAL_MESSAGE
#    define CNOR_QEMU_VIRTUAL_MESSAGE "CNOR: virtual memory OK\n"
#endif /* CNOR_QEMU_VIRTUAL_MESSAGE */

/**
 * @brief Output emitted only after CPU fault retry and breakpoint continuation work.
 */
#ifndef CNOR_QEMU_EXCEPTION_MESSAGE
#    define CNOR_QEMU_EXCEPTION_MESSAGE "CNOR: exceptions OK\n"
#endif /* CNOR_QEMU_EXCEPTION_MESSAGE */

/**
 * @brief Output emitted only after both stackful tasks finish.
 */
#ifndef CNOR_QEMU_TASK_MESSAGE
#    define CNOR_QEMU_TASK_MESSAGE "CNOR: tasks OK\n"
#endif /* CNOR_QEMU_TASK_MESSAGE */

/**
 * @brief Output emitted only after both non-yielding tasks complete.
 */
#ifndef CNOR_QEMU_PREEMPT_MESSAGE
#    define CNOR_QEMU_PREEMPT_MESSAGE "CNOR: preemption OK\n"
#endif /* CNOR_QEMU_PREEMPT_MESSAGE */

/**
 * @brief Output emitted only after peer and IRQ-woken tasks complete.
 */
#ifndef CNOR_QEMU_WAIT_MESSAGE
#    define CNOR_QEMU_WAIT_MESSAGE "CNOR: wait/wake OK\n"
#endif /* CNOR_QEMU_WAIT_MESSAGE */

/**
 * @brief Output emitted only after both timed sleeps expire and finish.
 */
#ifndef CNOR_QEMU_SLEEP_MESSAGE
#    define CNOR_QEMU_SLEEP_MESSAGE "CNOR: timed sleep OK\n"
#endif /* CNOR_QEMU_SLEEP_MESSAGE */

/**
 * @brief Interrupt-driven console input completion marker.
 */
#ifndef CNOR_QEMU_CONSOLE_MESSAGE
#    define CNOR_QEMU_CONSOLE_MESSAGE "CNOR: console input OK\n"
#endif /* CNOR_QEMU_CONSOLE_MESSAGE */
/**
 * @brief Notice after the command shell has ended by its exit command.
 */
#ifndef CNOR_QEMU_SHELL_MESSAGE
#    define CNOR_QEMU_SHELL_MESSAGE "CNOR: shell OK\n"
#endif /* CNOR_QEMU_SHELL_MESSAGE */

/**
 * @brief Optional native file-loader proof marker.
 */
#ifndef CNOR_X86_VFS_MESSAGE
#    if defined(CNOR_QEMU_USE_FAT32)
#        define CNOR_X86_VFS_MESSAGE                                                               \
            "CNOR: FAT32 LFN ELF file load OK\nCNOR: VFS ELF file load OK\nCNOR: VFS user file "   \
            "ABI OK\nCNOR: program launch OK\n"
#    elif defined(CNOR_QEMU_USE_FAT16)
#        define CNOR_X86_VFS_MESSAGE                                                               \
            "CNOR: FAT16 ELF file load OK\nCNOR: VFS ELF file load OK\nCNOR: VFS user file ABI "   \
            "OK\nCNOR: program launch OK\n"
#    elif defined(CNOR_QEMU_USE_VFS)
#        define CNOR_X86_VFS_MESSAGE                                                               \
            "CNOR: VFS ELF file load OK\nCNOR: VFS user file ABI OK\nCNOR: program launch OK\n"
#    else
#        define CNOR_X86_VFS_MESSAGE ""

#    endif /* defined(CNOR_QEMU_USE_FAT32) */

#endif /* CNOR_X86_VFS_MESSAGE */
/**
 * @brief Successful independent address-space, user-mode and IPC hardware probes.
 */
#ifndef CNOR_X86_TARGET_SPACE_MESSAGE
#    define CNOR_X86_TARGET_SPACE_MESSAGE                                                          \
        "CNOR: independent spaces OK\nCNOR: user mode, syscalls and IPC OK\n"                      \
        "CNOR: user continuation and blocking IPC OK\n"                                            \
        "CNOR: user preemption OK\n"                                                               \
        "CNOR: ELF32 process lifecycle OK\n"                                                       \
        "CNOR: process cancellation OK\n" CNOR_X86_VFS_MESSAGE

#endif /* CNOR_X86_TARGET_SPACE_MESSAGE */

#endif /* CNOR_QEMU_LAYOUT_H */
