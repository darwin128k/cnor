/**
 * @file
 * @brief QEMU PC smoke-test configuration, not portable kernel constants.
 */
#ifndef CNOR_QEMU_LAYOUT_H
#define CNOR_QEMU_LAYOUT_H

/**
 * @brief PC COM1 I/O address.
 */
#ifndef CNOR_QEMU_UART_PORT
#    define CNOR_QEMU_UART_PORT 0x3F8u
#endif

/**
 * @brief QEMU isa-debug-exit device I/O address.
 */
#ifndef CNOR_QEMU_EXIT_PORT
#    define CNOR_QEMU_EXIT_PORT 0xF4u
#endif

/**
 * @brief Success value written to the QEMU exit device.
 */
#ifndef CNOR_QEMU_EXIT_SUCCESS
#    define CNOR_QEMU_EXIT_SUCCESS 0x10u
#endif

/**
 * @brief Failure value written to the QEMU exit device.
 */
#ifndef CNOR_QEMU_EXIT_FAILURE
#    define CNOR_QEMU_EXIT_FAILURE 0x11u
#endif

/**
 * @brief Maximum normalized memory regions in the smoke test.
 */
#ifndef CNOR_QEMU_MEMORY_CAPACITY
#    define CNOR_QEMU_MEMORY_CAPACITY 64u
#endif

/**
 * @brief Identifier of the optional diagnostic module.
 */
#ifndef CNOR_QEMU_REPORT_MODULE
#    define CNOR_QEMU_REPORT_MODULE 1u
#endif
/**
 * @brief Output emitted only by successful kernel module initialization.
 */
#ifndef CNOR_QEMU_ENTRY_MESSAGE
#    define CNOR_QEMU_ENTRY_MESSAGE "CNOR: kernel entry OK\n"
#endif

/**
 * @brief Module identifier for the optional timer experiment.
 */
#ifndef CNOR_QEMU_CLOCK_MODULE
#    define CNOR_QEMU_CLOCK_MODULE 2u
#endif

/**
 * @brief Requested demonstration timer frequency in hertz.
 */
#ifndef CNOR_QEMU_CLOCK_HZ
#    define CNOR_QEMU_CLOCK_HZ 100u
#endif

/**
 * @brief Number of real delivered notifications required for success.
 */
#ifndef CNOR_QEMU_CLOCK_TICKS
#    define CNOR_QEMU_CLOCK_TICKS 3u
#endif

/**
 * @brief Output emitted only after the hardware timer experiment succeeds.
 */
#ifndef CNOR_QEMU_CLOCK_MESSAGE
#    define CNOR_QEMU_CLOCK_MESSAGE "CNOR: timer IRQ OK\n"
#endif

/**
 * @brief First address of the QEMU page arena, excluding conventional low RAM.
 */
#ifndef CNOR_QEMU_PHYSICAL_BASE
#    define CNOR_QEMU_PHYSICAL_BASE 0x100000u
#endif

/**
 * @brief Exclusive address limit of the demonstration arena (64 MiB).
 */
#ifndef CNOR_QEMU_PHYSICAL_LIMIT
#    define CNOR_QEMU_PHYSICAL_LIMIT 0x4000000u
#endif

/**
 * @brief Physical page size used by this target in bytes.
 */
#ifndef CNOR_QEMU_PAGE_SIZE
#    define CNOR_QEMU_PAGE_SIZE 4096u
#endif

/**
 * @brief Number of page slots covering the bounded QEMU arena.
 */
#ifndef CNOR_QEMU_PAGE_COUNT
#    define CNOR_QEMU_PAGE_COUNT                                                                   \
        ((CNOR_QEMU_PHYSICAL_LIMIT - CNOR_QEMU_PHYSICAL_BASE) / CNOR_QEMU_PAGE_SIZE)
#endif

/**
 * @brief First RAM probe pattern.
 */
#ifndef CNOR_QEMU_MEMORY_PATTERN_FIRST
#    define CNOR_QEMU_MEMORY_PATTERN_FIRST 0xC0DEC0DEu
#endif

/**
 * @brief Second distinct RAM probe pattern.
 */
#ifndef CNOR_QEMU_MEMORY_PATTERN_SECOND
#    define CNOR_QEMU_MEMORY_PATTERN_SECOND 0x53A9F18Bu
#endif

/**
 * @brief Message emitted only after the physical RAM probe succeeds.
 */
#ifndef CNOR_QEMU_MEMORY_MESSAGE
#    define CNOR_QEMU_MEMORY_MESSAGE "CNOR: physical memory OK\n"
#endif

/**
 * @brief Distinct virtual address for the paging demonstration.
 */
#ifndef CNOR_QEMU_VIRTUAL_ALIAS
#    define CNOR_QEMU_VIRTUAL_ALIAS 0x40000000u
#endif

/**
 * @brief Byte offset used to verify translation within an aliased page.
 */
#ifndef CNOR_QEMU_VIRTUAL_OFFSET
#    define CNOR_QEMU_VIRTUAL_OFFSET 64u
#endif

/**
 * @brief Output emitted only after hardware address translation succeeds.
 */
#ifndef CNOR_QEMU_VIRTUAL_MESSAGE
#    define CNOR_QEMU_VIRTUAL_MESSAGE "CNOR: virtual memory OK\n"
#endif

/**
 * @brief Output emitted only after CPU fault retry and breakpoint continuation work.
 */
#ifndef CNOR_QEMU_EXCEPTION_MESSAGE
#    define CNOR_QEMU_EXCEPTION_MESSAGE "CNOR: exceptions OK\n"
#endif

/**
 * @brief Number of tasks in the cooperative demonstration.
 */
#ifndef CNOR_QEMU_TASK_COUNT
#    define CNOR_QEMU_TASK_COUNT 2u
#endif

/**
 * @brief Number of intervals executed by each demonstration task.
 */
#ifndef CNOR_QEMU_TASK_INTERVALS
#    define CNOR_QEMU_TASK_INTERVALS 3u
#endif

/**
 * @brief Total expected scheduling intervals.
 */
#ifndef CNOR_QEMU_TASK_EVENTS
#    define CNOR_QEMU_TASK_EVENTS (CNOR_QEMU_TASK_COUNT * CNOR_QEMU_TASK_INTERVALS)
#endif

/**
 * @brief Pattern placed at each task stack's low boundary.
 */
#ifndef CNOR_QEMU_TASK_GUARD
#    define CNOR_QEMU_TASK_GUARD 0xC0A57AC5u
#endif

/**
 * @brief Output emitted only after both stackful tasks finish.
 */
#ifndef CNOR_QEMU_TASK_MESSAGE
#    define CNOR_QEMU_TASK_MESSAGE "CNOR: tasks OK\n"
#endif

/**
 * @brief Number of real timer notifications per preemptive execution interval.
 */
#ifndef CNOR_QEMU_PREEMPT_TICKS
#    define CNOR_QEMU_PREEMPT_TICKS 2u
#endif

/**
 * @brief Number of peer-dependent rendezvous rounds.
 */
#ifndef CNOR_QEMU_PREEMPT_ROUNDS
#    define CNOR_QEMU_PREEMPT_ROUNDS 3u
#endif

/**
 * @brief Maximum scheduling decisions before the smoke test fails.
 */
#ifndef CNOR_QEMU_PREEMPT_MAX_STEPS
#    define CNOR_QEMU_PREEMPT_MAX_STEPS 128u
#endif

/**
 * @brief Output emitted only after both non-yielding tasks complete.
 */
#ifndef CNOR_QEMU_PREEMPT_MESSAGE
#    define CNOR_QEMU_PREEMPT_MESSAGE "CNOR: preemption OK\n"
#endif

/**
 * @brief Output emitted only after peer and IRQ-woken tasks complete.
 */
#ifndef CNOR_QEMU_WAIT_MESSAGE
#    define CNOR_QEMU_WAIT_MESSAGE "CNOR: wait/wake OK\n"
#endif

/**
 * @brief Short task sleep measured in actual timer notifications.
 */
#ifndef CNOR_QEMU_SLEEP_SHORT
#    define CNOR_QEMU_SLEEP_SHORT 4u
#endif

/**
 * @brief Longer task sleep measured in actual timer notifications.
 */
#ifndef CNOR_QEMU_SLEEP_LONG
#    define CNOR_QEMU_SLEEP_LONG 8u
#endif

/**
 * @brief Bound the number of scheduling and idle-wait decisions.
 */
#ifndef CNOR_QEMU_SLEEP_MAX_STEPS
#    define CNOR_QEMU_SLEEP_MAX_STEPS 128u
#endif

/**
 * @brief Output emitted only after both timed sleeps expire and finish.
 */
#ifndef CNOR_QEMU_SLEEP_MESSAGE
#    define CNOR_QEMU_SLEEP_MESSAGE "CNOR: timed sleep OK\n"
#endif

#endif
