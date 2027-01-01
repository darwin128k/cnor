/**
 * @file
 * @brief Scalar user ABI for listing a directory.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_ABI_H
#define CNOR_SYS_USER_DIRECTORY_ABI_H

/**
 * @brief Read one entry: address of a terminated directory path and address of a request.
 *
 * The request consists of three little-endian words: zero-based position, buffer
 * address and buffer size. Returns the length of the name. The buffer receives
 * three little-endian words, the kind and the low and high half of the size, then the
 * time of the last change as in cnor/sys/user/datetime/abi.h and the terminated name. UNAVAILABLE ends the listing.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_READ
#    define CNOR_SYS_USER_DIRECTORY_READ 0x130u
#endif /* CNOR_SYS_USER_DIRECTORY_READ */
/**
 * @brief Request size in bytes.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_REQUEST_BYTES
#    define CNOR_SYS_USER_DIRECTORY_REQUEST_BYTES 12u
#endif /* CNOR_SYS_USER_DIRECTORY_REQUEST_BYTES */
/**
 * @brief Bytes in front of the name in the buffer.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_HEADER_BYTES
#    define CNOR_SYS_USER_DIRECTORY_HEADER_BYTES 20u
#endif /* CNOR_SYS_USER_DIRECTORY_HEADER_BYTES */
/**
 * @brief Offset of the last change in the buffer.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_WRITTEN
#    define CNOR_SYS_USER_DIRECTORY_WRITTEN 12u
#endif /* CNOR_SYS_USER_DIRECTORY_WRITTEN */
/**
 * @brief Kind value of a regular file.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_FILE
#    define CNOR_SYS_USER_DIRECTORY_FILE 1u
#endif /* CNOR_SYS_USER_DIRECTORY_FILE */
/**
 * @brief Kind value of a directory.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_DIRECTORY
#    define CNOR_SYS_USER_DIRECTORY_DIRECTORY 2u
#endif /* CNOR_SYS_USER_DIRECTORY_DIRECTORY */
/**
 * @brief Maximum pathname byte count including its terminating zero.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_PATH_BYTES
#    define CNOR_SYS_USER_DIRECTORY_PATH_BYTES 128u
#endif /* CNOR_SYS_USER_DIRECTORY_PATH_BYTES */
#if CNOR_SYS_USER_DIRECTORY_READ != 0x130u || CNOR_SYS_USER_DIRECTORY_REQUEST_BYTES != 12u ||      \
    CNOR_SYS_USER_DIRECTORY_HEADER_BYTES != 20u || CNOR_SYS_USER_DIRECTORY_WRITTEN != 12u ||       \
    CNOR_SYS_USER_DIRECTORY_FILE != 1u || CNOR_SYS_USER_DIRECTORY_DIRECTORY != 2u ||               \
    CNOR_SYS_USER_DIRECTORY_PATH_BYTES != 128u
#    error "Incompatible user directory ABI"

#endif /* CNOR user directory ABI constants */

#endif /* CNOR_SYS_USER_DIRECTORY_ABI_H */
