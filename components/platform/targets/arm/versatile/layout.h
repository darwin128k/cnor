/**
 * @file
 * @brief Versatile/PB board-specific smoke target configuration.
 */
#ifndef CNOR_VERSATILE_LAYOUT_H
#define CNOR_VERSATILE_LAYOUT_H

/**
 * @brief Configured RAM size for the direct ELF test (32 MiB).
 */
#ifndef CNOR_VERSATILE_RAM_SIZE
#    define CNOR_VERSATILE_RAM_SIZE 0x02000000u
#endif /* CNOR_VERSATILE_RAM_SIZE */

/**
 * @brief PL011 UART0 native register base.
 */
#ifndef CNOR_VERSATILE_UART_BASE
#    define CNOR_VERSATILE_UART_BASE 0x101F1000u
#endif /* CNOR_VERSATILE_UART_BASE */

/**
 * @brief PL181 native register base of the first card slot.
 */
#ifndef CNOR_VERSATILE_CARD_BASE
#    define CNOR_VERSATILE_CARD_BASE 0x10005000u
#endif /* CNOR_VERSATILE_CARD_BASE */
/**
 * @brief Base of the real-time clock.
 */
#ifndef CNOR_VERSATILE_RTC_BASE
#    define CNOR_VERSATILE_RTC_BASE 0x101E8000u
#endif /* CNOR_VERSATILE_RTC_BASE */
/**
 * @brief PL190 source wired to UART0.
 */
#ifndef CNOR_VERSATILE_UART_SOURCE
#    define CNOR_VERSATILE_UART_SOURCE 12u
#endif /* CNOR_VERSATILE_UART_SOURCE */

/**
 * @brief Integer divisor for board UART clock and 115200 baud.
 */
#ifndef CNOR_VERSATILE_UART_INTEGER
#    define CNOR_VERSATILE_UART_INTEGER 13u
#endif /* CNOR_VERSATILE_UART_INTEGER */

/**
 * @brief Fractional divisor for board UART clock and 115200 baud.
 */
#ifndef CNOR_VERSATILE_UART_FRACTION
#    define CNOR_VERSATILE_UART_FRACTION 1u
#endif /* CNOR_VERSATILE_UART_FRACTION */

/**
 * @brief PL190 native register base.
 */
#ifndef CNOR_VERSATILE_VIC_BASE
#    define CNOR_VERSATILE_VIC_BASE 0x10140000u
#endif /* CNOR_VERSATILE_VIC_BASE */

/**
 * @brief SP804 channel zero native register base.
 */
#ifndef CNOR_VERSATILE_TIMER_BASE
#    define CNOR_VERSATILE_TIMER_BASE 0x101E2000u
#endif /* CNOR_VERSATILE_TIMER_BASE */

/**
 * @brief PL190 source wired to the first SP804.
 */
#ifndef CNOR_VERSATILE_TIMER_SOURCE
#    define CNOR_VERSATILE_TIMER_SOURCE 4u
#endif /* CNOR_VERSATILE_TIMER_SOURCE */

/**
 * @brief Emulated SP804 input clock in hertz.
 */
#ifndef CNOR_VERSATILE_TIMER_INPUT
#    define CNOR_VERSATILE_TIMER_INPUT 1000000u
#endif /* CNOR_VERSATILE_TIMER_INPUT */

/**
 * @brief Requested timer notification frequency in hertz.
 */
#ifndef CNOR_VERSATILE_TIMER_HZ
#    define CNOR_VERSATILE_TIMER_HZ 100u
#endif /* CNOR_VERSATILE_TIMER_HZ */

/**
 * @brief Number of delivered ticks required for deadline success.
 */
#ifndef CNOR_VERSATILE_TIMER_TICKS
#    define CNOR_VERSATILE_TIMER_TICKS 3u
#endif /* CNOR_VERSATILE_TIMER_TICKS */

/**
 * @brief Bounded test arena starting above low vectors.
 */
#ifndef CNOR_VERSATILE_ARENA_BASE
#    define CNOR_VERSATILE_ARENA_BASE 0x10000u
#endif /* CNOR_VERSATILE_ARENA_BASE */

/**
 * @brief Exclusive end of the bounded test arena.
 */
#ifndef CNOR_VERSATILE_ARENA_LIMIT
#    define CNOR_VERSATILE_ARENA_LIMIT 0x100000u
#endif /* CNOR_VERSATILE_ARENA_LIMIT */

/**
 * @brief Page size selected for the portable allocator.
 */
#ifndef CNOR_VERSATILE_PAGE_SIZE
#    define CNOR_VERSATILE_PAGE_SIZE 4096u
#endif /* CNOR_VERSATILE_PAGE_SIZE */

/**
 * @brief Number of caller-owned physical page states.
 */
#ifndef CNOR_VERSATILE_PAGE_COUNT
#    define CNOR_VERSATILE_PAGE_COUNT                                                              \
        ((CNOR_VERSATILE_ARENA_LIMIT - CNOR_VERSATILE_ARENA_BASE) / CNOR_VERSATILE_PAGE_SIZE)

#endif /* CNOR_VERSATILE_PAGE_COUNT */

/**
 * @brief Identifier of the diagnostic module.
 */
#ifndef CNOR_VERSATILE_REPORT_MODULE
#    define CNOR_VERSATILE_REPORT_MODULE 1u
#endif /* CNOR_VERSATILE_REPORT_MODULE */

/**
 * @brief Identifier of the timer demonstration module.
 */
#ifndef CNOR_VERSATILE_CLOCK_MODULE
#    define CNOR_VERSATILE_CLOCK_MODULE 2u
#endif /* CNOR_VERSATILE_CLOCK_MODULE */

/**
 * @brief Distinct test word written to allocated ARM guest RAM.
 */
#ifndef CNOR_VERSATILE_RAM_PATTERN
#    define CNOR_VERSATILE_RAM_PATTERN 0xC4A01234u
#endif /* CNOR_VERSATILE_RAM_PATTERN */

/**
 * @brief Successful entry marker.
 */
#ifndef CNOR_VERSATILE_ENTRY_MESSAGE
#    define CNOR_VERSATILE_ENTRY_MESSAGE "CNOR ARM: kernel entry OK\n"
#endif /* CNOR_VERSATILE_ENTRY_MESSAGE */

/**
 * @brief Successful physical RAM probe marker.
 */
#ifndef CNOR_VERSATILE_MEMORY_MESSAGE
#    define CNOR_VERSATILE_MEMORY_MESSAGE "CNOR ARM: physical memory OK\n"
#endif /* CNOR_VERSATILE_MEMORY_MESSAGE */

/**
 * @brief Successful timer and independent deadline marker.
 */
#ifndef CNOR_VERSATILE_TIMER_MESSAGE
#    define CNOR_VERSATILE_TIMER_MESSAGE "CNOR ARM: timer IRQ and deadline OK\n"
#endif /* CNOR_VERSATILE_TIMER_MESSAGE */

/**
 * @brief Successful timer activation matched from board resources.
 */
#ifndef CNOR_VERSATILE_BINDING_MESSAGE
#    define CNOR_VERSATILE_BINDING_MESSAGE "CNOR ARM: described timer binding OK\n"
#endif /* CNOR_VERSATILE_BINDING_MESSAGE */

/**
 * @brief Successful driver activation using compiled DTB resources.
 */
#ifndef CNOR_VERSATILE_DTB_MESSAGE
#    define CNOR_VERSATILE_DTB_MESSAGE "CNOR ARM: DTB timer binding OK\n"
#endif /* CNOR_VERSATILE_DTB_MESSAGE */

/**
 * @brief Successful acquisition and reading of the published time service.
 */
#ifndef CNOR_VERSATILE_SERVICE_MESSAGE
#    define CNOR_VERSATILE_SERVICE_MESSAGE "CNOR ARM: native time service OK\n"
#endif /* CNOR_VERSATILE_SERVICE_MESSAGE */

/**
 * @brief Successful end of the complete ARM test.
 */
#ifndef CNOR_VERSATILE_SUCCESS_MESSAGE
#    define CNOR_VERSATILE_SUCCESS_MESSAGE "CNOR ARM: smoke OK\n"
#endif /* CNOR_VERSATILE_SUCCESS_MESSAGE */

/**
 * @brief Success marker of the shared native task probe.
 */
#ifndef CNOR_VERSATILE_TASK_MESSAGE
#    define CNOR_VERSATILE_TASK_MESSAGE "CNOR ARM: tasks OK\n"
#endif /* CNOR_VERSATILE_TASK_MESSAGE */

/**
 * @brief Successful ARM timer-driven task preemption marker.
 */
#ifndef CNOR_VERSATILE_PREEMPT_MESSAGE
#    define CNOR_VERSATILE_PREEMPT_MESSAGE "CNOR ARM: preemption OK\n"
#endif /* CNOR_VERSATILE_PREEMPT_MESSAGE */

/**
 * @brief ARM peer and IRQ-woken task completion marker.
 */
#ifndef CNOR_VERSATILE_WAIT_MESSAGE
#    define CNOR_VERSATILE_WAIT_MESSAGE "CNOR ARM: wait/wake OK\n"
#endif /* CNOR_VERSATILE_WAIT_MESSAGE */

/**
 * @brief ARM timed-sleep completion marker.
 */
#ifndef CNOR_VERSATILE_SLEEP_MESSAGE
#    define CNOR_VERSATILE_SLEEP_MESSAGE "CNOR ARM: timed sleep OK\n"
#endif /* CNOR_VERSATILE_SLEEP_MESSAGE */

/**
 * @brief Interrupt-driven console input completion marker.
 */
#ifndef CNOR_VERSATILE_CONSOLE_MESSAGE
#    define CNOR_VERSATILE_CONSOLE_MESSAGE "CNOR ARM: console input OK\n"
#endif /* CNOR_VERSATILE_CONSOLE_MESSAGE */
/**
 * @brief Notice after the command shell has ended by its exit command.
 */
#ifndef CNOR_VERSATILE_SHELL_MESSAGE
#    define CNOR_VERSATILE_SHELL_MESSAGE "CNOR ARM: shell OK\n"
#endif /* CNOR_VERSATILE_SHELL_MESSAGE */

/**
 * @brief Bound the deliberate already-pending IRQ idle probe.
 */
#ifndef CNOR_VERSATILE_PENDING_IDLE_LIMIT
#    define CNOR_VERSATILE_PENDING_IDLE_LIMIT 32u
#endif /* CNOR_VERSATILE_PENDING_IDLE_LIMIT */

/**
 * @brief Successful ARM hardware virtual-memory and fault retry probe.
 */
#ifndef CNOR_VERSATILE_VIRTUAL_MESSAGE
#    define CNOR_VERSATILE_VIRTUAL_MESSAGE "CNOR ARM: virtual memory and exceptions OK\n"
#endif /* CNOR_VERSATILE_VIRTUAL_MESSAGE */
/**
 * @brief Optional native file-loader proof marker.
 */
#ifndef CNOR_ARM_VFS_MESSAGE
#    if defined(CNOR_QEMU_USE_FAT32)
#        define CNOR_ARM_VFS_MESSAGE                                                               \
            "CNOR ARM: FAT32 LFN ELF file load OK\nCNOR ARM: VFS ELF file load OK\nCNOR ARM: VFS " \
            "user file ABI OK\nCNOR ARM: program launch OK\n"
#    elif defined(CNOR_QEMU_USE_FAT16)
#        define CNOR_ARM_VFS_MESSAGE                                                               \
            "CNOR ARM: FAT16 ELF file load OK\nCNOR ARM: VFS ELF file load OK\nCNOR ARM: VFS "     \
            "user file ABI OK\nCNOR ARM: program launch OK\n"
#    elif defined(CNOR_QEMU_USE_VFS)
#        define CNOR_ARM_VFS_MESSAGE                                                               \
            "CNOR ARM: VFS ELF file load OK\nCNOR ARM: VFS user file ABI OK\n"                     \
            "CNOR ARM: program launch OK\n"
#    else
#        define CNOR_ARM_VFS_MESSAGE ""

#    endif /* defined(CNOR_QEMU_USE_FAT32) */

#endif /* CNOR_ARM_VFS_MESSAGE */
/**
 * @brief Successful independent address-space, user-mode and IPC hardware probes.
 */
#ifndef CNOR_ARM_TARGET_SPACE_MESSAGE
#    define CNOR_ARM_TARGET_SPACE_MESSAGE                                                          \
        "CNOR ARM: independent spaces OK\nCNOR ARM: user mode, syscalls and IPC OK\n"              \
        "CNOR ARM: user continuation and blocking IPC OK\n"                                        \
        "CNOR ARM: user preemption OK\n"                                                           \
        "CNOR ARM: ELF32 process lifecycle OK\n"                                                   \
        "CNOR ARM: process cancellation OK\n" CNOR_ARM_VFS_MESSAGE

#endif /* CNOR_ARM_TARGET_SPACE_MESSAGE */

#endif /* CNOR_VERSATILE_LAYOUT_H */
