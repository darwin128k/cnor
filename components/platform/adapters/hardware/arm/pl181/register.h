/**
 * @file
 * @brief PL181 multimedia card interface registers and bits.
 */
#ifndef CNOR_ARM_PL181_REGISTER_H
#define CNOR_ARM_PL181_REGISTER_H

/**
 * @brief Power control register.
 */
#ifndef CNOR_PL181_POWER
#    define CNOR_PL181_POWER 0x00u
#endif /* CNOR_PL181_POWER */
/**
 * @brief Clock control register.
 */
#ifndef CNOR_PL181_CLOCK
#    define CNOR_PL181_CLOCK 0x04u
#endif /* CNOR_PL181_CLOCK */
/**
 * @brief Command argument register.
 */
#ifndef CNOR_PL181_ARGUMENT
#    define CNOR_PL181_ARGUMENT 0x08u
#endif /* CNOR_PL181_ARGUMENT */
/**
 * @brief Command register.
 */
#ifndef CNOR_PL181_COMMAND
#    define CNOR_PL181_COMMAND 0x0cu
#endif /* CNOR_PL181_COMMAND */
/**
 * @brief First of four response registers.
 */
#ifndef CNOR_PL181_RESPONSE
#    define CNOR_PL181_RESPONSE 0x14u
#endif /* CNOR_PL181_RESPONSE */
/**
 * @brief Data timeout in card clocks.
 */
#ifndef CNOR_PL181_TIMEOUT
#    define CNOR_PL181_TIMEOUT 0x24u
#endif /* CNOR_PL181_TIMEOUT */
/**
 * @brief Data length in bytes.
 */
#ifndef CNOR_PL181_LENGTH
#    define CNOR_PL181_LENGTH 0x28u
#endif /* CNOR_PL181_LENGTH */
/**
 * @brief Data control register.
 */
#ifndef CNOR_PL181_CONTROL
#    define CNOR_PL181_CONTROL 0x2cu
#endif /* CNOR_PL181_CONTROL */
/**
 * @brief Status register.
 */
#ifndef CNOR_PL181_STATUS
#    define CNOR_PL181_STATUS 0x34u
#endif /* CNOR_PL181_STATUS */
/**
 * @brief Clear register of the latched status bits.
 */
#ifndef CNOR_PL181_CLEAR
#    define CNOR_PL181_CLEAR 0x38u
#endif /* CNOR_PL181_CLEAR */
/**
 * @brief Mask of the first interrupt line.
 */
#ifndef CNOR_PL181_MASK_FIRST
#    define CNOR_PL181_MASK_FIRST 0x3cu
#endif /* CNOR_PL181_MASK_FIRST */
/**
 * @brief Mask of the second interrupt line.
 */
#ifndef CNOR_PL181_MASK_SECOND
#    define CNOR_PL181_MASK_SECOND 0x40u
#endif /* CNOR_PL181_MASK_SECOND */
/**
 * @brief Data queue.
 */
#ifndef CNOR_PL181_FIFO
#    define CNOR_PL181_FIFO 0x80u
#endif /* CNOR_PL181_FIFO */
/**
 * @brief Distance between two registers in bytes.
 */
#ifndef CNOR_PL181_WORD
#    define CNOR_PL181_WORD 4u
#endif /* CNOR_PL181_WORD */
/**
 * @brief Supply is rising.
 */
#ifndef CNOR_PL181_POWER_UP
#    define CNOR_PL181_POWER_UP 0x02u
#endif /* CNOR_PL181_POWER_UP */
/**
 * @brief Supply is on.
 */
#ifndef CNOR_PL181_POWER_ON
#    define CNOR_PL181_POWER_ON 0x03u
#endif /* CNOR_PL181_POWER_ON */
/**
 * @brief Drive the card clock.
 */
#ifndef CNOR_PL181_CLOCK_ENABLE
#    define CNOR_PL181_CLOCK_ENABLE 0x100u
#endif /* CNOR_PL181_CLOCK_ENABLE */
/**
 * @brief Largest divisor, below 400 kHz for every permitted input clock.
 */
#ifndef CNOR_PL181_CLOCK_IDENTIFY
#    define CNOR_PL181_CLOCK_IDENTIFY 0xffu
#endif /* CNOR_PL181_CLOCK_IDENTIFY */
/**
 * @brief Divisor that a polled queue can follow.
 */
#ifndef CNOR_PL181_CLOCK_TRANSFER
#    define CNOR_PL181_CLOCK_TRANSFER 0x02u
#endif /* CNOR_PL181_CLOCK_TRANSFER */
/**
 * @brief Wait for an answer.
 */
#ifndef CNOR_PL181_COMMAND_RESPONSE
#    define CNOR_PL181_COMMAND_RESPONSE 0x040u
#endif /* CNOR_PL181_COMMAND_RESPONSE */
/**
 * @brief The answer has four words.
 */
#ifndef CNOR_PL181_COMMAND_LONG
#    define CNOR_PL181_COMMAND_LONG 0x080u
#endif /* CNOR_PL181_COMMAND_LONG */
/**
 * @brief Send the command.
 */
#ifndef CNOR_PL181_COMMAND_ENABLE
#    define CNOR_PL181_COMMAND_ENABLE 0x400u
#endif /* CNOR_PL181_COMMAND_ENABLE */
/**
 * @brief Enabled transfer of 512-byte blocks to the card.
 */
#ifndef CNOR_PL181_CONTROL_SEND
#    define CNOR_PL181_CONTROL_SEND 0x91u
#endif /* CNOR_PL181_CONTROL_SEND */
/**
 * @brief Enabled transfer of 512-byte blocks from the card.
 */
#ifndef CNOR_PL181_CONTROL_RECEIVE
#    define CNOR_PL181_CONTROL_RECEIVE 0x93u
#endif /* CNOR_PL181_CONTROL_RECEIVE */
/**
 * @brief The answer had an invalid checksum.
 */
#ifndef CNOR_PL181_STATUS_CHECKSUM
#    define CNOR_PL181_STATUS_CHECKSUM 0x001u
#endif /* CNOR_PL181_STATUS_CHECKSUM */
/**
 * @brief No answer arrived.
 */
#ifndef CNOR_PL181_STATUS_TIMEOUT
#    define CNOR_PL181_STATUS_TIMEOUT 0x004u
#endif /* CNOR_PL181_STATUS_TIMEOUT */
/**
 * @brief A valid answer arrived.
 */
#ifndef CNOR_PL181_STATUS_ANSWERED
#    define CNOR_PL181_STATUS_ANSWERED 0x040u
#endif /* CNOR_PL181_STATUS_ANSWERED */
/**
 * @brief A command without an answer was sent.
 */
#ifndef CNOR_PL181_STATUS_SENT
#    define CNOR_PL181_STATUS_SENT 0x080u
#endif /* CNOR_PL181_STATUS_SENT */
/**
 * @brief Data checksum, data timeout, queue underrun and overrun.
 */
#ifndef CNOR_PL181_STATUS_DATA_ERRORS
#    define CNOR_PL181_STATUS_DATA_ERRORS 0x03au
#endif /* CNOR_PL181_STATUS_DATA_ERRORS */
/**
 * @brief A data block was transferred with a valid checksum.
 */
#ifndef CNOR_PL181_STATUS_DATA_END
#    define CNOR_PL181_STATUS_DATA_END 0x400u
#endif /* CNOR_PL181_STATUS_DATA_END */
/**
 * @brief The queue accepts no further word.
 */
#ifndef CNOR_PL181_STATUS_SEND_FULL
#    define CNOR_PL181_STATUS_SEND_FULL 0x10000u
#endif /* CNOR_PL181_STATUS_SEND_FULL */
/**
 * @brief The queue holds a received word.
 */
#ifndef CNOR_PL181_STATUS_RECEIVED
#    define CNOR_PL181_STATUS_RECEIVED 0x200000u
#endif /* CNOR_PL181_STATUS_RECEIVED */
/**
 * @brief Every latched status bit.
 */
#ifndef CNOR_PL181_CLEAR_ALL
#    define CNOR_PL181_CLEAR_ALL 0x7ffu
#endif /* CNOR_PL181_CLEAR_ALL */
/**
 * @brief Largest data timeout; the poll bound ends a transfer earlier.
 */
#ifndef CNOR_PL181_TIMEOUT_MAX
#    define CNOR_PL181_TIMEOUT_MAX 0xffffffffu
#endif /* CNOR_PL181_TIMEOUT_MAX */
/**
 * @brief Register reads that let the supply and the clock settle.
 */
#ifndef CNOR_PL181_SETTLE_READS
#    define CNOR_PL181_SETTLE_READS 10000u
#endif /* CNOR_PL181_SETTLE_READS */
/**
 * @brief Bound of one wait in status reads.
 */
#ifndef CNOR_PL181_POLL_LIMIT
#    define CNOR_PL181_POLL_LIMIT 10000000u
#endif /* CNOR_PL181_POLL_LIMIT */
/**
 * @brief Words of a long answer.
 */
#ifndef CNOR_PL181_RESPONSE_WORDS
#    define CNOR_PL181_RESPONSE_WORDS 4u
#endif /* CNOR_PL181_RESPONSE_WORDS */
/**
 * @brief Length of one data block in bytes.
 */
#ifndef CNOR_PL181_BLOCK_BYTES
#    define CNOR_PL181_BLOCK_BYTES 512u
#endif /* CNOR_PL181_BLOCK_BYTES */

#endif /* CNOR_ARM_PL181_REGISTER_H */
