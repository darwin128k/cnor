/**
 * @file
 * @brief Device-independent native user file fixture data and path policy.
 */
#ifndef CNOR_QEMU_PROGRAM_FILE_LAYOUT_H
#define CNOR_QEMU_PROGRAM_FILE_LAYOUT_H

/**
 * @brief Writable file granted to the test process.
 */
#ifndef CNOR_QEMU_FILE_PATH
#    define CNOR_QEMU_FILE_PATH "/ram/data"

#endif /* CNOR_QEMU_FILE_PATH */
/**
 * @brief Existing file deliberately not granted.
 */
#ifndef CNOR_QEMU_FILE_SECRET
#    define CNOR_QEMU_FILE_SECRET "/ram/secret"

#endif /* CNOR_QEMU_FILE_SECRET */
/**
 * @brief File granted only read access.
 */
#ifndef CNOR_QEMU_FILE_READONLY
#    define CNOR_QEMU_FILE_READONLY "/ram/readonly"

#endif /* CNOR_QEMU_FILE_READONLY */
/**
 * @brief Exact payload length.
 */
#ifndef CNOR_QEMU_FILE_BYTES
#    define CNOR_QEMU_FILE_BYTES 8u

#endif /* CNOR_QEMU_FILE_BYTES */
/**
 * @brief First byte of the payload sequence.
 */
#ifndef CNOR_QEMU_FILE_FIRST
#    define CNOR_QEMU_FILE_FIRST 0x31u

#endif /* CNOR_QEMU_FILE_FIRST */

#endif /* CNOR_QEMU_PROGRAM_FILE_LAYOUT_H */
