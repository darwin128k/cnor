/**
 * @file
 * @brief Register-only user probe ABI, shared by C and assembler.
 */
#ifndef CNOR_QEMU_USER_LAYOUT_H
#define CNOR_QEMU_USER_LAYOUT_H
/**
 * @brief User instruction page virtual base.
 */
#ifndef CNOR_QEMU_USER_CODE
#    define CNOR_QEMU_USER_CODE 0x40000000
#endif
/**
 * @brief User data and stack page virtual base.
 */
#ifndef CNOR_QEMU_USER_DATA
#    define CNOR_QEMU_USER_DATA 0x40001000
#endif
/**
 * @brief Deliberate shared page for the non-yielding rendezvous fixture.
 */
#ifndef CNOR_QEMU_USER_SHARED
#    define CNOR_QEMU_USER_SHARED 0x40002000
#endif
/**
 * @brief First process's shared rendezvous word.
 */
#ifndef CNOR_QEMU_USER_FLAG_A
#    define CNOR_QEMU_USER_FLAG_A 0
#endif
/**
 * @brief Second process's shared rendezvous word.
 */
#ifndef CNOR_QEMU_USER_FLAG_B
#    define CNOR_QEMU_USER_FLAG_B 4
#endif
/**
 * @brief First rendezvous phase.
 */
#ifndef CNOR_QEMU_USER_PHASE_ONE
#    define CNOR_QEMU_USER_PHASE_ONE 1
#endif
/**
 * @brief Second rendezvous phase.
 */
#ifndef CNOR_QEMU_USER_PHASE_TWO
#    define CNOR_QEMU_USER_PHASE_TWO 2
#endif
/**
 * @brief First non-yielding preemption probe role.
 */
#ifndef CNOR_QEMU_USER_BUSY_A
#    define CNOR_QEMU_USER_BUSY_A 7
#endif
/**
 * @brief Second non-yielding preemption probe role.
 */
#ifndef CNOR_QEMU_USER_BUSY_B
#    define CNOR_QEMU_USER_BUSY_B 8
#endif
/**
 * @brief Byte offset of role selector in the user data page.
 */
#ifndef CNOR_QEMU_USER_ROLE
#    define CNOR_QEMU_USER_ROLE 0
#endif
/**
 * @brief Byte offset of private payload in the user data page.
 */
#ifndef CNOR_QEMU_USER_PAYLOAD
#    define CNOR_QEMU_USER_PAYLOAD 4
#endif
/**
 * @brief Byte offset for message received by user code.
 */
#ifndef CNOR_QEMU_USER_RECEIVED
#    define CNOR_QEMU_USER_RECEIVED 8
#endif
/**
 * @brief Byte offset of fault probe address.
 */
#ifndef CNOR_QEMU_USER_FAULT_ADDRESS
#    define CNOR_QEMU_USER_FAULT_ADDRESS 12
#endif
/**
 * @brief First trusted process identifier and initial sending role.
 */
#ifndef CNOR_QEMU_USER_A
#    define CNOR_QEMU_USER_A 1
#endif
/**
 * @brief Second trusted process identifier and reply role.
 */
#ifndef CNOR_QEMU_USER_B
#    define CNOR_QEMU_USER_B 2
#endif
/**
 * @brief Role receiving a reply in the first process.
 */
#ifndef CNOR_QEMU_USER_REPLY
#    define CNOR_QEMU_USER_REPLY 3
#endif
/**
 * @brief Role probing a forbidden read.
 */
#ifndef CNOR_QEMU_USER_READ_FAULT
#    define CNOR_QEMU_USER_READ_FAULT 4
#endif
/**
 * @brief Role probing a forbidden write.
 */
#ifndef CNOR_QEMU_USER_WRITE_FAULT
#    define CNOR_QEMU_USER_WRITE_FAULT 5
#endif
/**
 * @brief Role probing a forbidden instruction fetch.
 */
#ifndef CNOR_QEMU_USER_EXEC_FAULT
#    define CNOR_QEMU_USER_EXEC_FAULT 6
#endif
/**
 * @brief Scalar exit system call number.
 */
#ifndef CNOR_QEMU_USER_EXIT
#    define CNOR_QEMU_USER_EXIT 1
#endif
/**
 * @brief Scalar send system call number.
 */
#ifndef CNOR_QEMU_USER_SEND
#    define CNOR_QEMU_USER_SEND 2
#endif
/**
 * @brief Scalar receive system call number.
 */
#ifndef CNOR_QEMU_USER_RECEIVE
#    define CNOR_QEMU_USER_RECEIVE 3
#endif
/**
 * @brief Yield the current user continuation.
 */
#ifndef CNOR_QEMU_USER_YIELD
#    define CNOR_QEMU_USER_YIELD 4
#endif
/**
 * @brief Wait until a message is available in the caller's mailbox.
 */
#ifndef CNOR_QEMU_USER_WAIT
#    define CNOR_QEMU_USER_WAIT 5
#endif
/**
 * @brief Unsupported operation used by the user probe.
 */
#ifndef CNOR_QEMU_USER_UNKNOWN
#    define CNOR_QEMU_USER_UNKNOWN 99
#endif
/**
 * @brief User-visible successful return code.
 */
#ifndef CNOR_QEMU_USER_OK
#    define CNOR_QEMU_USER_OK 0
#endif
/**
 * @brief User-visible unsupported operation return code.
 */
#ifndef CNOR_QEMU_USER_UNSUPPORTED
#    define CNOR_QEMU_USER_UNSUPPORTED 1
#endif
/**
 * @brief User-visible denied operation return code.
 */
#ifndef CNOR_QEMU_USER_DENIED
#    define CNOR_QEMU_USER_DENIED 2
#endif
/**
 * @brief Successful explicit user exit code.
 */
#ifndef CNOR_QEMU_USER_SUCCESS
#    define CNOR_QEMU_USER_SUCCESS 0x51
#endif
/**
 * @brief Explicit user failure exit code.
 */
#ifndef CNOR_QEMU_USER_FAILURE
#    define CNOR_QEMU_USER_FAILURE 0x52
#endif
#endif
