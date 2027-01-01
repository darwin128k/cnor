/**
 * @file
 * @brief Scalar user file ABI using bounded little-endian I/O requests.
 */
#ifndef CNOR_SYS_USER_FILE_ABI_H
#define CNOR_SYS_USER_FILE_ABI_H

/**
 * @brief Open a terminated user pathname with a scalar access mode.
 */
#ifndef CNOR_SYS_USER_FILE_OPEN
#    define CNOR_SYS_USER_FILE_OPEN 0x110u
#endif /* CNOR_SYS_USER_FILE_OPEN */
/**
 * @brief Read through a file token and user I/O descriptor address.
 */
#ifndef CNOR_SYS_USER_FILE_READ
#    define CNOR_SYS_USER_FILE_READ 0x111u
#endif /* CNOR_SYS_USER_FILE_READ */
/**
 * @brief Write through a file token and user I/O descriptor address.
 */
#ifndef CNOR_SYS_USER_FILE_WRITE
#    define CNOR_SYS_USER_FILE_WRITE 0x112u
#endif /* CNOR_SYS_USER_FILE_WRITE */
/**
 * @brief Seek a file token to an absolute unsigned 32-bit byte offset.
 */
#ifndef CNOR_SYS_USER_FILE_SEEK
#    define CNOR_SYS_USER_FILE_SEEK 0x113u
#endif /* CNOR_SYS_USER_FILE_SEEK */
/**
 * @brief Close a file token; the second argument must be zero.
 */
#ifndef CNOR_SYS_USER_FILE_CLOSE
#    define CNOR_SYS_USER_FILE_CLOSE 0x114u
#endif /* CNOR_SYS_USER_FILE_CLOSE */
/**
 * @brief Query size of a live file fitting the 32-bit scalar result.
 */
#ifndef CNOR_SYS_USER_FILE_SIZE
#    define CNOR_SYS_USER_FILE_SIZE 0x115u
#endif /* CNOR_SYS_USER_FILE_SIZE */
/**
 * @brief Create an empty file from a user pathname; the second argument must be zero.
 */
#ifndef CNOR_SYS_USER_FILE_CREATE
#    define CNOR_SYS_USER_FILE_CREATE 0x116u
#endif /* CNOR_SYS_USER_FILE_CREATE */
/**
 * @brief Set the length of a file token to an unsigned 32-bit byte count.
 */
#ifndef CNOR_SYS_USER_FILE_RESIZE
#    define CNOR_SYS_USER_FILE_RESIZE 0x117u
#endif /* CNOR_SYS_USER_FILE_RESIZE */
/**
 * @brief Remove a file or an empty directory by a user pathname; the second argument must be zero.
 */
#ifndef CNOR_SYS_USER_FILE_REMOVE
#    define CNOR_SYS_USER_FILE_REMOVE 0x118u
#endif /* CNOR_SYS_USER_FILE_REMOVE */
/**
 * @brief Create an empty directory from a user pathname; the second argument must be zero.
 */
#ifndef CNOR_SYS_USER_FILE_MKDIR
#    define CNOR_SYS_USER_FILE_MKDIR 0x119u
#endif /* CNOR_SYS_USER_FILE_MKDIR */
/**
 * @brief Rename or move an entry from a first to a second user pathname.
 */
#ifndef CNOR_SYS_USER_FILE_RENAME
#    define CNOR_SYS_USER_FILE_RENAME 0x11au
#endif /* CNOR_SYS_USER_FILE_RENAME */
/**
 * @brief Largest extension by one call in bytes, because the kernel fills it with zeros.
 */
#ifndef CNOR_SYS_USER_FILE_GROWTH_BYTES
#    define CNOR_SYS_USER_FILE_GROWTH_BYTES 0x10000u
#endif /* CNOR_SYS_USER_FILE_GROWTH_BYTES */
/**
 * @brief Maximum pathname byte count including its terminating zero.
 */
#ifndef CNOR_SYS_USER_FILE_PATH_BYTES
#    define CNOR_SYS_USER_FILE_PATH_BYTES 128u
#endif /* CNOR_SYS_USER_FILE_PATH_BYTES */
/**
 * @brief Byte count of two little-endian 32-bit words: buffer address and length.
 */
#ifndef CNOR_SYS_USER_FILE_IO_BYTES
#    define CNOR_SYS_USER_FILE_IO_BYTES 8u
#endif /* CNOR_SYS_USER_FILE_IO_BYTES */
#if CNOR_SYS_USER_FILE_OPEN != 0x110u || CNOR_SYS_USER_FILE_READ != 0x111u ||                      \
    CNOR_SYS_USER_FILE_WRITE != 0x112u || CNOR_SYS_USER_FILE_SEEK != 0x113u ||                     \
    CNOR_SYS_USER_FILE_CLOSE != 0x114u || CNOR_SYS_USER_FILE_SIZE != 0x115u ||                     \
    CNOR_SYS_USER_FILE_CREATE != 0x116u || CNOR_SYS_USER_FILE_RESIZE != 0x117u ||                  \
    CNOR_SYS_USER_FILE_REMOVE != 0x118u || CNOR_SYS_USER_FILE_MKDIR != 0x119u ||                   \
    CNOR_SYS_USER_FILE_RENAME != 0x11au || CNOR_SYS_USER_FILE_GROWTH_BYTES != 0x10000u ||          \
    CNOR_SYS_USER_FILE_IO_BYTES != 8u || CNOR_SYS_USER_FILE_PATH_BYTES != 128u
#    error "Incompatible version-one user file ABI"

#endif /* CNOR user file ABI constants */

#endif /* CNOR_SYS_USER_FILE_ABI_H */
