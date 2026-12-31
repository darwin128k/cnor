/**
 * @file
 * @brief Memory Stick PRO on-wire command and attribute format constants.
 */
#ifndef CNOR_FS_MSTICK_FORMAT_H
#define CNOR_FS_MSTICK_FORMAT_H

/**
 * @brief Card data unit size in bytes.
 */
#ifndef CNOR_FS_MSTICK_SECTOR
#    define CNOR_FS_MSTICK_SECTOR 512u
#endif /* CNOR_FS_MSTICK_SECTOR */
/**
 * @brief Read one long data packet.
 */
#ifndef CNOR_FS_MSTICK_TPC_LONG_READ
#    define CNOR_FS_MSTICK_TPC_LONG_READ 0x2u
#endif /* CNOR_FS_MSTICK_TPC_LONG_READ */
/**
 * @brief Read the selected card register window.
 */
#ifndef CNOR_FS_MSTICK_TPC_REG_READ
#    define CNOR_FS_MSTICK_TPC_REG_READ 0x4u
#endif /* CNOR_FS_MSTICK_TPC_REG_READ */
/**
 * @brief Read card interrupt flags.
 */
#ifndef CNOR_FS_MSTICK_TPC_INT
#    define CNOR_FS_MSTICK_TPC_INT 0x7u
#endif /* CNOR_FS_MSTICK_TPC_INT */
/**
 * @brief Select read and write card register windows.
 */
#ifndef CNOR_FS_MSTICK_TPC_WINDOW
#    define CNOR_FS_MSTICK_TPC_WINDOW 0x8u
#endif /* CNOR_FS_MSTICK_TPC_WINDOW */
/**
 * @brief Set command and its address/count parameters.
 */
#ifndef CNOR_FS_MSTICK_TPC_EXT_CMD
#    define CNOR_FS_MSTICK_TPC_EXT_CMD 0x9u
#endif /* CNOR_FS_MSTICK_TPC_EXT_CMD */
/**
 * @brief Read user data.
 */
#ifndef CNOR_FS_MSTICK_CMD_READ
#    define CNOR_FS_MSTICK_CMD_READ 0x20u
#endif /* CNOR_FS_MSTICK_CMD_READ */
/**
 * @brief Read card attribute space.
 */
#ifndef CNOR_FS_MSTICK_CMD_ATTRIBUTES
#    define CNOR_FS_MSTICK_CMD_ATTRIBUTES 0x24u
#endif /* CNOR_FS_MSTICK_CMD_ATTRIBUTES */
/**
 * @brief Card rejected command.
 */
#ifndef CNOR_FS_MSTICK_INT_REJECT
#    define CNOR_FS_MSTICK_INT_REJECT 0x01u
#endif /* CNOR_FS_MSTICK_INT_REJECT */
/**
 * @brief Card requests buffer transfer.
 */
#ifndef CNOR_FS_MSTICK_INT_REQUEST
#    define CNOR_FS_MSTICK_INT_REQUEST 0x20u
#endif /* CNOR_FS_MSTICK_INT_REQUEST */
/**
 * @brief Card error flag.
 */
#ifndef CNOR_FS_MSTICK_INT_ERROR
#    define CNOR_FS_MSTICK_INT_ERROR 0x40u
#endif /* CNOR_FS_MSTICK_INT_ERROR */
/**
 * @brief Card command end flag.
 */
#ifndef CNOR_FS_MSTICK_INT_END
#    define CNOR_FS_MSTICK_INT_END 0x80u
#endif /* CNOR_FS_MSTICK_INT_END */
/**
 * @brief Card identity register base.
 */
#ifndef CNOR_FS_MSTICK_ID_OFFSET
#    define CNOR_FS_MSTICK_ID_OFFSET 4u
#endif /* CNOR_FS_MSTICK_ID_OFFSET */
/**
 * @brief Length of card identity registers.
 */
#ifndef CNOR_FS_MSTICK_ID_BYTES
#    define CNOR_FS_MSTICK_ID_BYTES 4u
#endif /* CNOR_FS_MSTICK_ID_BYTES */
/**
 * @brief Memory Stick PRO card type.
 */
#ifndef CNOR_FS_MSTICK_ID_TYPE
#    define CNOR_FS_MSTICK_ID_TYPE 1u
#endif /* CNOR_FS_MSTICK_ID_TYPE */
/**
 * @brief Identity category offset.
 */
#ifndef CNOR_FS_MSTICK_ID_CATEGORY
#    define CNOR_FS_MSTICK_ID_CATEGORY 2u
#endif /* CNOR_FS_MSTICK_ID_CATEGORY */
/**
 * @brief Identity class offset.
 */
#ifndef CNOR_FS_MSTICK_ID_CLASS
#    define CNOR_FS_MSTICK_ID_CLASS 3u
#endif /* CNOR_FS_MSTICK_ID_CLASS */
/**
 * @brief Byte count of the register window request.
 */
#ifndef CNOR_FS_MSTICK_WINDOW_BYTES
#    define CNOR_FS_MSTICK_WINDOW_BYTES 4u
#endif /* CNOR_FS_MSTICK_WINDOW_BYTES */
/**
 * @brief Extended command packet bytes.
 */
#ifndef CNOR_FS_MSTICK_COMMAND_BYTES
#    define CNOR_FS_MSTICK_COMMAND_BYTES 7u
#endif /* CNOR_FS_MSTICK_COMMAND_BYTES */
/**
 * @brief Maximum transfer units per extended command.
 */
#ifndef CNOR_FS_MSTICK_MAX_COUNT
#    define CNOR_FS_MSTICK_MAX_COUNT 65535u
#endif /* CNOR_FS_MSTICK_MAX_COUNT */
/**
 * @brief Maximum card interrupt flag samples per requested state.
 */
#ifndef CNOR_FS_MSTICK_POLL_LIMIT
#    define CNOR_FS_MSTICK_POLL_LIMIT 4096u
#endif /* CNOR_FS_MSTICK_POLL_LIMIT */
/**
 * @brief Attribute directory signature.
 */
#ifndef CNOR_FS_MSTICK_ATTR_SIGNATURE
#    define CNOR_FS_MSTICK_ATTR_SIGNATURE 0xa5c3u
#endif /* CNOR_FS_MSTICK_ATTR_SIGNATURE */
/**
 * @brief Attribute entry count byte offset.
 */
#ifndef CNOR_FS_MSTICK_ATTR_COUNT
#    define CNOR_FS_MSTICK_ATTR_COUNT 4u
#endif /* CNOR_FS_MSTICK_ATTR_COUNT */
/**
 * @brief First attribute entry offset.
 */
#ifndef CNOR_FS_MSTICK_ATTR_FIRST
#    define CNOR_FS_MSTICK_ATTR_FIRST 16u
#endif /* CNOR_FS_MSTICK_ATTR_FIRST */
/**
 * @brief Length of an attribute directory entry.
 */
#ifndef CNOR_FS_MSTICK_ATTR_ENTRY_BYTES
#    define CNOR_FS_MSTICK_ATTR_ENTRY_BYTES 12u
#endif /* CNOR_FS_MSTICK_ATTR_ENTRY_BYTES */
/**
 * @brief Attribute entry byte length field offset.
 */
#ifndef CNOR_FS_MSTICK_ATTR_SIZE
#    define CNOR_FS_MSTICK_ATTR_SIZE 4u
#endif /* CNOR_FS_MSTICK_ATTR_SIZE */
/**
 * @brief Attribute entry identifier offset.
 */
#ifndef CNOR_FS_MSTICK_ATTR_ID
#    define CNOR_FS_MSTICK_ATTR_ID 8u
#endif /* CNOR_FS_MSTICK_ATTR_ID */
/**
 * @brief System information attribute identifier.
 */
#ifndef CNOR_FS_MSTICK_ATTR_SYSINFO
#    define CNOR_FS_MSTICK_ATTR_SYSINFO 0x10u
#endif /* CNOR_FS_MSTICK_ATTR_SYSINFO */
/**
 * @brief Minimum system information prefix needed for capacity.
 */
#ifndef CNOR_FS_MSTICK_SYSINFO_BYTES
#    define CNOR_FS_MSTICK_SYSINFO_BYTES 46u
#endif /* CNOR_FS_MSTICK_SYSINFO_BYTES */
/**
 * @brief System information allocation block size offset.
 */
#ifndef CNOR_FS_MSTICK_SYSINFO_BLOCK_SIZE
#    define CNOR_FS_MSTICK_SYSINFO_BLOCK_SIZE 2u
#endif /* CNOR_FS_MSTICK_SYSINFO_BLOCK_SIZE */
/**
 * @brief System information total allocation block count offset.
 */
#ifndef CNOR_FS_MSTICK_SYSINFO_BLOCK_COUNT
#    define CNOR_FS_MSTICK_SYSINFO_BLOCK_COUNT 4u
#endif /* CNOR_FS_MSTICK_SYSINFO_BLOCK_COUNT */
/**
 * @brief System information user allocation block count offset.
 */
#ifndef CNOR_FS_MSTICK_SYSINFO_USER_COUNT
#    define CNOR_FS_MSTICK_SYSINFO_USER_COUNT 6u
#endif /* CNOR_FS_MSTICK_SYSINFO_USER_COUNT */
/**
 * @brief System information logical data unit size offset.
 */
#ifndef CNOR_FS_MSTICK_SYSINFO_UNIT_SIZE
#    define CNOR_FS_MSTICK_SYSINFO_UNIT_SIZE 44u
#endif /* CNOR_FS_MSTICK_SYSINFO_UNIT_SIZE */
/**
 * @brief Conservative maximum accessible attribute bytes.
 */
#ifndef CNOR_FS_MSTICK_ATTRIBUTE_LIMIT
#    define CNOR_FS_MSTICK_ATTRIBUTE_LIMIT 1048576u
#endif /* CNOR_FS_MSTICK_ATTRIBUTE_LIMIT */
/**
 * @brief Number of bits in one encoded byte.
 */
#ifndef CNOR_FS_MSTICK_BYTE_SHIFT
#    define CNOR_FS_MSTICK_BYTE_SHIFT 8u
#endif /* CNOR_FS_MSTICK_BYTE_SHIFT */

#endif /* CNOR_FS_MSTICK_FORMAT_H */
