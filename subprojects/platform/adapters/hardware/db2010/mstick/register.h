/**
 * @file
 * @brief W810 DB2010 Memory Stick controller and GPIO register facts.
 */
#ifndef CNOR_DB2010_MSTICK_REGISTER_H
#define CNOR_DB2010_MSTICK_REGISTER_H
/**
 * @brief Memory Stick controller MMIO base.
 */
#ifndef CNOR_DB2010_MSTICK_BASE
#    define CNOR_DB2010_MSTICK_BASE 0xfc010000u
#endif
/**
 * @brief Minimum host register extent.
 */
#ifndef CNOR_DB2010_MSTICK_EXTENT
#    define CNOR_DB2010_MSTICK_EXTENT 0x40u
#endif
/**
 * @brief GPIO bank MMIO base.
 */
#ifndef CNOR_DB2010_MSTICK_GPIO_BASE
#    define CNOR_DB2010_MSTICK_GPIO_BASE 0xf9000000u
#endif
/**
 * @brief Minimum GPIO register extent.
 */
#ifndef CNOR_DB2010_MSTICK_GPIO_EXTENT
#    define CNOR_DB2010_MSTICK_GPIO_EXTENT 0x2cu
#endif
/**
 * @brief Card power GPIO data register offset.
 */
#ifndef CNOR_DB2010_MSTICK_POWER
#    define CNOR_DB2010_MSTICK_POWER 0x1eu
#endif
/**
 * @brief Card power enable bit.
 */
#ifndef CNOR_DB2010_MSTICK_POWER_BIT
#    define CNOR_DB2010_MSTICK_POWER_BIT 0x10u
#endif
/**
 * @brief Card insertion GPIO data register offset.
 */
#ifndef CNOR_DB2010_MSTICK_DETECT
#    define CNOR_DB2010_MSTICK_DETECT 0x28u
#endif
/**
 * @brief Card insertion GPIO direction register offset.
 */
#ifndef CNOR_DB2010_MSTICK_DIRECTION
#    define CNOR_DB2010_MSTICK_DIRECTION 0x2au
#endif
/**
 * @brief Active-low card insertion bit.
 */
#ifndef CNOR_DB2010_MSTICK_DETECT_BIT
#    define CNOR_DB2010_MSTICK_DETECT_BIT 0x04u
#endif
/**
 * @brief TPC command register offset.
 */
#ifndef CNOR_DB2010_MSTICK_COMMAND
#    define CNOR_DB2010_MSTICK_COMMAND 0x00u
#endif
/**
 * @brief Packet status and write-one-to-clear register offset.
 */
#ifndef CNOR_DB2010_MSTICK_STATUS
#    define CNOR_DB2010_MSTICK_STATUS 0x0cu
#endif
/**
 * @brief Controller interrupt enable register offset.
 */
#ifndef CNOR_DB2010_MSTICK_IRQ_CONTROL
#    define CNOR_DB2010_MSTICK_IRQ_CONTROL 0x10u
#endif
/**
 * @brief FIFO transfer width register offset.
 */
#ifndef CNOR_DB2010_MSTICK_FIFO_WIDTH
#    define CNOR_DB2010_MSTICK_FIFO_WIDTH 0x1cu
#endif
/**
 * @brief Read FIFO register offset.
 */
#ifndef CNOR_DB2010_MSTICK_RX
#    define CNOR_DB2010_MSTICK_RX 0x20u
#endif
/**
 * @brief Write FIFO register offset.
 */
#ifndef CNOR_DB2010_MSTICK_TX
#    define CNOR_DB2010_MSTICK_TX 0x24u
#endif
/**
 * @brief Read FIFO occupancy register offset.
 */
#ifndef CNOR_DB2010_MSTICK_FILL
#    define CNOR_DB2010_MSTICK_FILL 0x2cu
#endif
/**
 * @brief Word-width read FIFO selection.
 */
#ifndef CNOR_DB2010_MSTICK_RX_WORD
#    define CNOR_DB2010_MSTICK_RX_WORD 0x03u
#endif
/**
 * @brief Receive occupancy field mask.
 */
#ifndef CNOR_DB2010_MSTICK_RX_FILL_MASK
#    define CNOR_DB2010_MSTICK_RX_FILL_MASK 0xffu
#endif
/**
 * @brief Transport packet complete status.
 */
#ifndef CNOR_DB2010_MSTICK_DONE
#    define CNOR_DB2010_MSTICK_DONE 0x80u
#endif
/**
 * @brief Card interrupt asserted status.
 */
#ifndef CNOR_DB2010_MSTICK_CARD_INT
#    define CNOR_DB2010_MSTICK_CARD_INT 0x40u
#endif
/**
 * @brief Transport timeout status.
 */
#ifndef CNOR_DB2010_MSTICK_TIMEOUT
#    define CNOR_DB2010_MSTICK_TIMEOUT 0x02u
#endif
/**
 * @brief Position of the transport command selector.
 */
#ifndef CNOR_DB2010_MSTICK_TPC_SHIFT
#    define CNOR_DB2010_MSTICK_TPC_SHIFT 12u
#endif
/**
 * @brief Bounded register polling budget for the controller.
 */
#ifndef CNOR_DB2010_MSTICK_POLL_LIMIT
#    define CNOR_DB2010_MSTICK_POLL_LIMIT 2000000u
#endif
/**
 * @brief Bytes consumed by one word FIFO read.
 */
#ifndef CNOR_DB2010_MSTICK_WORD_BYTES
#    define CNOR_DB2010_MSTICK_WORD_BYTES 4u
#endif
#endif
