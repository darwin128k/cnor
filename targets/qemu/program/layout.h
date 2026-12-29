/**
 * @file
 * @brief Shared test ELF image addresses and scalar syscall ABI.
 */
#ifndef CNOR_QEMU_PROGRAM_LAYOUT_H
#define CNOR_QEMU_PROGRAM_LAYOUT_H
/**
 * @brief Read-only executable virtual base.
 */
#ifndef CNOR_QEMU_PROGRAM_CODE
#    define CNOR_QEMU_PROGRAM_CODE 0x40000000
#endif

/**
 * @brief Writable data segment virtual base.
 */
#ifndef CNOR_QEMU_PROGRAM_DATA
#    define CNOR_QEMU_PROGRAM_DATA 0x40001000
#endif

/**
 * @brief Writable stack page virtual base.
 */
#ifndef CNOR_QEMU_PROGRAM_STACK
#    define CNOR_QEMU_PROGRAM_STACK 0x40008000
#endif

/**
 * @brief Page size in bytes.
 */
#ifndef CNOR_QEMU_PROGRAM_PAGE
#    define CNOR_QEMU_PROGRAM_PAGE 4096
#endif

/**
 * @brief Exclusive permitted test user range.
 */
#ifndef CNOR_QEMU_PROGRAM_USER_END
#    define CNOR_QEMU_PROGRAM_USER_END 0x40100000
#endif

/**
 * @brief Read trusted process role.
 */
#ifndef CNOR_QEMU_PROGRAM_ROLE
#    define CNOR_QEMU_PROGRAM_ROLE 1
#endif

/**
 * @brief Publish a rendezvous phase.
 */
#ifndef CNOR_QEMU_PROGRAM_PHASE
#    define CNOR_QEMU_PROGRAM_PHASE 2
#endif

/**
 * @brief Read peer's published phase.
 */
#ifndef CNOR_QEMU_PROGRAM_PEER
#    define CNOR_QEMU_PROGRAM_PEER 3
#endif

/**
 * @brief Exit with a scalar result.
 */
#ifndef CNOR_QEMU_PROGRAM_EXIT
#    define CNOR_QEMU_PROGRAM_EXIT 4
#endif

/**
 * @brief Successful syscall status.
 */
#ifndef CNOR_QEMU_PROGRAM_OK
#    define CNOR_QEMU_PROGRAM_OK 0
#endif

/**
 * @brief First process role.
 */
#ifndef CNOR_QEMU_PROGRAM_PRIMARY
#    define CNOR_QEMU_PROGRAM_PRIMARY 1
#endif

/**
 * @brief Second process role.
 */
#ifndef CNOR_QEMU_PROGRAM_SECONDARY
#    define CNOR_QEMU_PROGRAM_SECONDARY 2
#endif

/**
 * @brief First rendezvous phase.
 */
#ifndef CNOR_QEMU_PROGRAM_PHASE_ONE
#    define CNOR_QEMU_PROGRAM_PHASE_ONE 1
#endif

/**
 * @brief Final rendezvous phase.
 */
#ifndef CNOR_QEMU_PROGRAM_PHASE_TWO
#    define CNOR_QEMU_PROGRAM_PHASE_TWO 2
#endif

/**
 * @brief Successful explicit exit code.
 */
#ifndef CNOR_QEMU_PROGRAM_SUCCESS
#    define CNOR_QEMU_PROGRAM_SUCCESS 0x61
#endif

/**
 * @brief Failure exit code.
 */
#ifndef CNOR_QEMU_PROGRAM_FAILURE
#    define CNOR_QEMU_PROGRAM_FAILURE 0x62
#endif

/**
 * @brief Initialized writable data word.
 */
#ifndef CNOR_QEMU_PROGRAM_INITIAL
#    define CNOR_QEMU_PROGRAM_INITIAL 0xc012ab34
#endif

/**
 * @brief Uninitialized words spanning more than one page.
 */
#ifndef CNOR_QEMU_PROGRAM_BSS_WORDS
#    define CNOR_QEMU_PROGRAM_BSS_WORDS 1025
#endif
/**
 * @brief Number of simultaneously loaded test processes.
 */
#ifndef CNOR_QEMU_PROGRAM_INSTANCES
#    define CNOR_QEMU_PROGRAM_INSTANCES 2u
#endif
/**
 * @brief Block on a private notification in the cancellation fixture.
 */
#ifndef CNOR_QEMU_PROGRAM_WAIT
#    define CNOR_QEMU_PROGRAM_WAIT 5
#endif
/**
 * @brief Role waiting on an empty mailbox.
 */
#ifndef CNOR_QEMU_PROGRAM_WAIT_IPC
#    define CNOR_QEMU_PROGRAM_WAIT_IPC 3
#endif
/**
 * @brief Role waiting on an armed logical deadline.
 */
#ifndef CNOR_QEMU_PROGRAM_WAIT_SLEEP
#    define CNOR_QEMU_PROGRAM_WAIT_SLEEP 4
#endif
/**
 * @brief Replacement process role that exits after checking its private image.
 */
#ifndef CNOR_QEMU_PROGRAM_EXIT_ONLY
#    define CNOR_QEMU_PROGRAM_EXIT_ONLY 5
#endif
/**
 * @brief Logical deadline delay used by the cancellation fixture.
 */
#ifndef CNOR_QEMU_PROGRAM_CANCEL_TICKS
#    define CNOR_QEMU_PROGRAM_CANCEL_TICKS 5u
#endif
/**
 * @brief Voluntarily suspend in the cancellation fixture.
 */
#ifndef CNOR_QEMU_PROGRAM_YIELD
#    define CNOR_QEMU_PROGRAM_YIELD 6
#endif
/**
 * @brief Role that must be cancelled after a voluntary yield.
 */
#ifndef CNOR_QEMU_PROGRAM_SUSPEND
#    define CNOR_QEMU_PROGRAM_SUSPEND 6
#endif
/**
 * @brief Role exercising the device-independent user service ABI.
 */
#ifndef CNOR_QEMU_PROGRAM_SERVICES
#    define CNOR_QEMU_PROGRAM_SERVICES 7u
#endif
/**
 * @brief Role exercising the optional user file syscall namespace.
 */
#ifndef CNOR_QEMU_PROGRAM_FILE
#    define CNOR_QEMU_PROGRAM_FILE 8u
#endif
/**
 * @brief Last enabled test role in the selected fixture composition.
 */
#ifndef CNOR_QEMU_PROGRAM_LAST_ROLE
#    if defined(CNOR_QEMU_USE_VFS)
#        define CNOR_QEMU_PROGRAM_LAST_ROLE CNOR_QEMU_PROGRAM_FILE
#    else
#        define CNOR_QEMU_PROGRAM_LAST_ROLE CNOR_QEMU_PROGRAM_SERVICES
#    endif
#endif
#endif
