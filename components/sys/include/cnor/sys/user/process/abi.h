/**
 * @file
 * @brief Scalar user ABI for running other programs.
 */
#ifndef CNOR_SYS_USER_PROCESS_ABI_H
#define CNOR_SYS_USER_PROCESS_ABI_H

/**
 * @brief Request a program: address of its terminated pathname and address of a
 * terminated argument text, or zero for an empty one. Returns a token at once,
 * the start itself happens later.
 */
#ifndef CNOR_SYS_USER_PROCESS_RUN
#    define CNOR_SYS_USER_PROCESS_RUN 0x120u
#endif /* CNOR_SYS_USER_PROCESS_RUN */
/**
 * @brief Sleep until the program of a token has ended; the second argument must be zero.
 */
#ifndef CNOR_SYS_USER_PROCESS_WAIT
#    define CNOR_SYS_USER_PROCESS_WAIT 0x121u
#endif /* CNOR_SYS_USER_PROCESS_WAIT */
/**
 * @brief Query the state of a token without waiting; the second argument must be zero.
 */
#ifndef CNOR_SYS_USER_PROCESS_STATUS
#    define CNOR_SYS_USER_PROCESS_STATUS 0x122u
#endif /* CNOR_SYS_USER_PROCESS_STATUS */
/**
 * @brief Return the exit code of an ended program and release its token; the
 * second argument must be zero. The code is zero unless the program exited.
 */
#ifndef CNOR_SYS_USER_PROCESS_COLLECT
#    define CNOR_SYS_USER_PROCESS_COLLECT 0x123u
#endif /* CNOR_SYS_USER_PROCESS_COLLECT */

/**
 * @brief Copy the terminated argument text of the calling program: buffer address
 * and buffer size. Returns the length of the text.
 */
#ifndef CNOR_SYS_USER_PROCESS_ARGUMENT
#    define CNOR_SYS_USER_PROCESS_ARGUMENT 0x124u
#endif /* CNOR_SYS_USER_PROCESS_ARGUMENT */

/**
 * @brief State value: the program waits for its start or has not ended.
 */
#ifndef CNOR_SYS_USER_PROCESS_LIVE
#    define CNOR_SYS_USER_PROCESS_LIVE 0u
#endif /* CNOR_SYS_USER_PROCESS_LIVE */
/**
 * @brief State value: the program ended by itself with an exit code.
 */
#ifndef CNOR_SYS_USER_PROCESS_EXITED
#    define CNOR_SYS_USER_PROCESS_EXITED 1u
#endif /* CNOR_SYS_USER_PROCESS_EXITED */
/**
 * @brief State value: a memory fault ended the program.
 */
#ifndef CNOR_SYS_USER_PROCESS_FAULTED
#    define CNOR_SYS_USER_PROCESS_FAULTED 2u
#endif /* CNOR_SYS_USER_PROCESS_FAULTED */
/**
 * @brief State value: the kernel cancelled the program.
 */
#ifndef CNOR_SYS_USER_PROCESS_CANCELLED
#    define CNOR_SYS_USER_PROCESS_CANCELLED 3u
#endif /* CNOR_SYS_USER_PROCESS_CANCELLED */
/**
 * @brief State value: the program could not be started or executed.
 */
#ifndef CNOR_SYS_USER_PROCESS_FAILED
#    define CNOR_SYS_USER_PROCESS_FAILED 4u
#endif /* CNOR_SYS_USER_PROCESS_FAILED */
/**
 * @brief Maximum pathname byte count including its terminating zero.
 */
#ifndef CNOR_SYS_USER_PROCESS_PATH_BYTES
#    define CNOR_SYS_USER_PROCESS_PATH_BYTES 128u
#endif /* CNOR_SYS_USER_PROCESS_PATH_BYTES */
/**
 * @brief Maximum argument byte count including its terminating zero.
 */
#ifndef CNOR_SYS_USER_PROCESS_ARGUMENT_BYTES
#    define CNOR_SYS_USER_PROCESS_ARGUMENT_BYTES 128u
#endif /* CNOR_SYS_USER_PROCESS_ARGUMENT_BYTES */
#if CNOR_SYS_USER_PROCESS_RUN != 0x120u || CNOR_SYS_USER_PROCESS_WAIT != 0x121u ||                 \
    CNOR_SYS_USER_PROCESS_STATUS != 0x122u || CNOR_SYS_USER_PROCESS_COLLECT != 0x123u ||           \
    CNOR_SYS_USER_PROCESS_LIVE != 0u || CNOR_SYS_USER_PROCESS_EXITED != 1u ||                      \
    CNOR_SYS_USER_PROCESS_FAULTED != 2u || CNOR_SYS_USER_PROCESS_CANCELLED != 3u ||                \
    CNOR_SYS_USER_PROCESS_FAILED != 4u || CNOR_SYS_USER_PROCESS_PATH_BYTES != 128u ||              \
    CNOR_SYS_USER_PROCESS_ARGUMENT != 0x124u || CNOR_SYS_USER_PROCESS_ARGUMENT_BYTES != 128u
#    error "Incompatible user process ABI"

#endif /* CNOR user process ABI constants */

#endif /* CNOR_SYS_USER_PROCESS_ABI_H */
