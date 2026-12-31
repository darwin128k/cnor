/**
 * @file
 * @brief SD memory card commands, status bits and capacity fields.
 */
#ifndef CNOR_FS_SD_FORMAT_H
#define CNOR_FS_SD_FORMAT_H

/**
 * @brief Block size of every supported transfer in bytes.
 */
#ifndef CNOR_FS_SD_BLOCK_BYTES
#    define CNOR_FS_SD_BLOCK_BYTES 512u
#endif /* CNOR_FS_SD_BLOCK_BYTES */
/**
 * @brief Base-two logarithm of the block size.
 */
#ifndef CNOR_FS_SD_BLOCK_SHIFT
#    define CNOR_FS_SD_BLOCK_SHIFT 9u
#endif /* CNOR_FS_SD_BLOCK_SHIFT */
/**
 * @brief Command: return to the idle state.
 */
#ifndef CNOR_FS_SD_RESET
#    define CNOR_FS_SD_RESET 0u
#endif /* CNOR_FS_SD_RESET */
/**
 * @brief Command: send the card identification.
 */
#ifndef CNOR_FS_SD_IDENTIFY
#    define CNOR_FS_SD_IDENTIFY 2u
#endif /* CNOR_FS_SD_IDENTIFY */
/**
 * @brief Command: choose a bus address.
 */
#ifndef CNOR_FS_SD_ADDRESS
#    define CNOR_FS_SD_ADDRESS 3u
#endif /* CNOR_FS_SD_ADDRESS */
/**
 * @brief Command: enter the transfer state.
 */
#ifndef CNOR_FS_SD_SELECT
#    define CNOR_FS_SD_SELECT 7u
#endif /* CNOR_FS_SD_SELECT */
/**
 * @brief Command: check the supply voltage, unknown to old cards.
 */
#ifndef CNOR_FS_SD_CONDITION
#    define CNOR_FS_SD_CONDITION 8u
#endif /* CNOR_FS_SD_CONDITION */
/**
 * @brief Command: send the card-specific data.
 */
#ifndef CNOR_FS_SD_CAPACITY
#    define CNOR_FS_SD_CAPACITY 9u
#endif /* CNOR_FS_SD_CAPACITY */
/**
 * @brief Command: send the card status.
 */
#ifndef CNOR_FS_SD_STATUS
#    define CNOR_FS_SD_STATUS 13u
#endif /* CNOR_FS_SD_STATUS */
/**
 * @brief Command: set the block length of cards that count in bytes.
 */
#ifndef CNOR_FS_SD_LENGTH
#    define CNOR_FS_SD_LENGTH 16u
#endif /* CNOR_FS_SD_LENGTH */
/**
 * @brief Command: read one block.
 */
#ifndef CNOR_FS_SD_READ
#    define CNOR_FS_SD_READ 17u
#endif /* CNOR_FS_SD_READ */
/**
 * @brief Command: write one block.
 */
#ifndef CNOR_FS_SD_WRITE
#    define CNOR_FS_SD_WRITE 24u
#endif /* CNOR_FS_SD_WRITE */
/**
 * @brief Application command: start the card and report its operating conditions.
 */
#ifndef CNOR_FS_SD_OPERATE
#    define CNOR_FS_SD_OPERATE 41u
#endif /* CNOR_FS_SD_OPERATE */
/**
 * @brief Command: the next command is an application command.
 */
#ifndef CNOR_FS_SD_APPLICATION
#    define CNOR_FS_SD_APPLICATION 55u
#endif /* CNOR_FS_SD_APPLICATION */
/**
 * @brief Check pattern and 2.7 to 3.6 volts, echoed by the card.
 */
#ifndef CNOR_FS_SD_CONDITION_PATTERN
#    define CNOR_FS_SD_CONDITION_PATTERN 0x1aau
#endif /* CNOR_FS_SD_CONDITION_PATTERN */
/**
 * @brief Echoed bits of the voltage check.
 */
#ifndef CNOR_FS_SD_CONDITION_MASK
#    define CNOR_FS_SD_CONDITION_MASK 0xfffu
#endif /* CNOR_FS_SD_CONDITION_MASK */
/**
 * @brief Offered operating voltages from 2.7 to 3.6 volts.
 */
#ifndef CNOR_FS_SD_VOLTAGES
#    define CNOR_FS_SD_VOLTAGES 0x00ff8000u
#endif /* CNOR_FS_SD_VOLTAGES */
/**
 * @brief Offer or report of block addressing.
 */
#ifndef CNOR_FS_SD_HIGH_CAPACITY
#    define CNOR_FS_SD_HIGH_CAPACITY 0x40000000u
#endif /* CNOR_FS_SD_HIGH_CAPACITY */
/**
 * @brief The card has finished its start.
 */
#ifndef CNOR_FS_SD_POWERED
#    define CNOR_FS_SD_POWERED 0x80000000u
#endif /* CNOR_FS_SD_POWERED */
/**
 * @brief Position of the bus address in answers and arguments.
 */
#ifndef CNOR_FS_SD_ADDRESS_MASK
#    define CNOR_FS_SD_ADDRESS_MASK 0xffff0000u
#endif /* CNOR_FS_SD_ADDRESS_MASK */
/**
 * @brief Every status bit that reports an error or a locked card.
 */
#ifndef CNOR_FS_SD_STATUS_ERRORS
#    define CNOR_FS_SD_STATUS_ERRORS 0xfff98008u
#endif /* CNOR_FS_SD_STATUS_ERRORS */
/**
 * @brief The card can take the next block.
 */
#ifndef CNOR_FS_SD_STATUS_READY
#    define CNOR_FS_SD_STATUS_READY 0x00000100u
#endif /* CNOR_FS_SD_STATUS_READY */
/**
 * @brief Position of the card state in the status.
 */
#ifndef CNOR_FS_SD_STATUS_STATE_SHIFT
#    define CNOR_FS_SD_STATUS_STATE_SHIFT 9u
#endif /* CNOR_FS_SD_STATUS_STATE_SHIFT */
/**
 * @brief Width of the card state after the shift.
 */
#ifndef CNOR_FS_SD_STATUS_STATE_MASK
#    define CNOR_FS_SD_STATUS_STATE_MASK 0xfu
#endif /* CNOR_FS_SD_STATUS_STATE_MASK */
/**
 * @brief Card state between two transfers.
 */
#ifndef CNOR_FS_SD_STATE_TRANSFER
#    define CNOR_FS_SD_STATE_TRANSFER 4u
#endif /* CNOR_FS_SD_STATE_TRANSFER */
/**
 * @brief Bound of the start, which may take one second.
 */
#ifndef CNOR_FS_SD_POWER_ATTEMPTS
#    define CNOR_FS_SD_POWER_ATTEMPTS 20000u
#endif /* CNOR_FS_SD_POWER_ATTEMPTS */
/**
 * @brief Bound of storing one block, which may take half a second.
 */
#ifndef CNOR_FS_SD_STORE_ATTEMPTS
#    define CNOR_FS_SD_STORE_ATTEMPTS 200000u
#endif /* CNOR_FS_SD_STORE_ATTEMPTS */
/**
 * @brief Number of words in a long answer.
 */
#ifndef CNOR_FS_SD_LONG_WORDS
#    define CNOR_FS_SD_LONG_WORDS 4u
#endif /* CNOR_FS_SD_LONG_WORDS */
/**
 * @brief Position of the layout version in the first capacity word.
 */
#ifndef CNOR_FS_SD_CSD_VERSION_SHIFT
#    define CNOR_FS_SD_CSD_VERSION_SHIFT 30u
#endif /* CNOR_FS_SD_CSD_VERSION_SHIFT */
/**
 * @brief Version one: position of the block length exponent in the second word.
 */
#ifndef CNOR_FS_SD_CSD_LENGTH_SHIFT
#    define CNOR_FS_SD_CSD_LENGTH_SHIFT 16u
#endif /* CNOR_FS_SD_CSD_LENGTH_SHIFT */
/**
 * @brief Version one: width of the block length exponent.
 */
#ifndef CNOR_FS_SD_CSD_LENGTH_MASK
#    define CNOR_FS_SD_CSD_LENGTH_MASK 0xfu
#endif /* CNOR_FS_SD_CSD_LENGTH_MASK */
/**
 * @brief Version one: largest block length exponent.
 */
#ifndef CNOR_FS_SD_CSD_LENGTH_MAX
#    define CNOR_FS_SD_CSD_LENGTH_MAX 11u
#endif /* CNOR_FS_SD_CSD_LENGTH_MAX */
/**
 * @brief Version one: size bits in the second word.
 */
#ifndef CNOR_FS_SD_CSD_SIZE_HIGH_MASK
#    define CNOR_FS_SD_CSD_SIZE_HIGH_MASK 0x3ffu
#endif /* CNOR_FS_SD_CSD_SIZE_HIGH_MASK */
/**
 * @brief Version one: number of size bits in the third word.
 */
#ifndef CNOR_FS_SD_CSD_SIZE_HIGH_SHIFT
#    define CNOR_FS_SD_CSD_SIZE_HIGH_SHIFT 2u
#endif /* CNOR_FS_SD_CSD_SIZE_HIGH_SHIFT */
/**
 * @brief Version one: position of the size bits in the third word.
 */
#ifndef CNOR_FS_SD_CSD_SIZE_LOW_SHIFT
#    define CNOR_FS_SD_CSD_SIZE_LOW_SHIFT 30u
#endif /* CNOR_FS_SD_CSD_SIZE_LOW_SHIFT */
/**
 * @brief Version one: position of the size exponent in the third word.
 */
#ifndef CNOR_FS_SD_CSD_FACTOR_SHIFT
#    define CNOR_FS_SD_CSD_FACTOR_SHIFT 15u
#endif /* CNOR_FS_SD_CSD_FACTOR_SHIFT */
/**
 * @brief Version one: width of the size exponent.
 */
#ifndef CNOR_FS_SD_CSD_FACTOR_MASK
#    define CNOR_FS_SD_CSD_FACTOR_MASK 7u
#endif /* CNOR_FS_SD_CSD_FACTOR_MASK */
/**
 * @brief Version one: constant part of the size exponent.
 */
#ifndef CNOR_FS_SD_CSD_FACTOR_BIAS
#    define CNOR_FS_SD_CSD_FACTOR_BIAS 2u
#endif /* CNOR_FS_SD_CSD_FACTOR_BIAS */
/**
 * @brief Version two: size bits in the second word.
 */
#ifndef CNOR_FS_SD_CSD_WIDE_HIGH_MASK
#    define CNOR_FS_SD_CSD_WIDE_HIGH_MASK 0x3fu
#endif /* CNOR_FS_SD_CSD_WIDE_HIGH_MASK */
/**
 * @brief Version two: number of size bits in the third word.
 */
#ifndef CNOR_FS_SD_CSD_WIDE_HIGH_SHIFT
#    define CNOR_FS_SD_CSD_WIDE_HIGH_SHIFT 16u
#endif /* CNOR_FS_SD_CSD_WIDE_HIGH_SHIFT */
/**
 * @brief Version two: blocks per size unit of 512 KiB, as an exponent.
 */
#ifndef CNOR_FS_SD_CSD_WIDE_UNIT_SHIFT
#    define CNOR_FS_SD_CSD_WIDE_UNIT_SHIFT 10u
#endif /* CNOR_FS_SD_CSD_WIDE_UNIT_SHIFT */

#endif /* CNOR_FS_SD_FORMAT_H */
