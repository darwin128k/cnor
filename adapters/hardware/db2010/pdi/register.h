/**
 * @file
 * @brief Register addresses and bounded PDI packet program from the DB2010 model.
 */
#ifndef CNOR_DB2010_PDI_REGISTER_H
#define CNOR_DB2010_PDI_REGISTER_H
/**
 * @brief PDI register-bank physical base.
 */
#ifndef CNOR_DB2010_PDI_BASE
#    define CNOR_DB2010_PDI_BASE 0xf7000100u
#endif

/**
 * @brief Native register window extent in bytes.
 */
#ifndef CNOR_DB2010_PDI_EXTENT
#    define CNOR_DB2010_PDI_EXTENT 0x100u
#endif

/**
 * @brief Offset of data latch zero; subsequent latches descend by one word.
 */
#ifndef CNOR_DB2010_PDI_DATA_ZERO
#    define CNOR_DB2010_PDI_DATA_ZERO 0x7cu
#endif

/**
 * @brief Register-select mask offset.
 */
#ifndef CNOR_DB2010_PDI_MASK
#    define CNOR_DB2010_PDI_MASK 0x8cu
#endif

/**
 * @brief Control register offset.
 */
#ifndef CNOR_DB2010_PDI_CONTROL
#    define CNOR_DB2010_PDI_CONTROL 0x90u
#endif

/**
 * @brief Packet configuration register offset.
 */
#ifndef CNOR_DB2010_PDI_CONFIG
#    define CNOR_DB2010_PDI_CONFIG 0xf8u
#endif

/**
 * @brief Busy status register offset.
 */
#ifndef CNOR_DB2010_PDI_STATUS
#    define CNOR_DB2010_PDI_STATUS 0xf4u
#endif

/**
 * @brief Packet trigger register offset.
 */
#ifndef CNOR_DB2010_PDI_TRIGGER
#    define CNOR_DB2010_PDI_TRIGGER 0xdcu
#endif

/**
 * @brief Modeled synchronous packet configuration.
 */
#ifndef CNOR_DB2010_PDI_PACKET_CONFIG
#    define CNOR_DB2010_PDI_PACKET_CONFIG 0x200u
#endif

/**
 * @brief Start one programmed PIO packet.
 */
#ifndef CNOR_DB2010_PDI_PACKET_TRIGGER
#    define CNOR_DB2010_PDI_PACKET_TRIGGER 1u
#endif

/**
 * @brief Maximum status polls per synchronous transfer.
 */
#ifndef CNOR_DB2010_PDI_BUSY_LIMIT
#    define CNOR_DB2010_PDI_BUSY_LIMIT 100000u
#endif

/**
 * @brief PDI register word size.
 */
#ifndef CNOR_DB2010_PDI_WORD_BYTES
#    define CNOR_DB2010_PDI_WORD_BYTES 4u
#endif

/**
 * @brief Bits in a native packet byte.
 */
#ifndef CNOR_DB2010_PDI_BYTE_BITS
#    define CNOR_DB2010_PDI_BYTE_BITS 8u
#endif

/**
 * @brief Register-select mask width.
 */
#ifndef CNOR_DB2010_PDI_MASK_BITS
#    define CNOR_DB2010_PDI_MASK_BITS 32u
#endif

/**
 * @brief Maximum bytes in a modeled PIO packet.
 */
#ifndef CNOR_DB2010_PDI_PACKET_BYTES
#    define CNOR_DB2010_PDI_PACKET_BYTES 24u
#endif

/**
 * @brief Number of data latch words.
 */
#ifndef CNOR_DB2010_PDI_DATA_WORDS
#    define CNOR_DB2010_PDI_DATA_WORDS 6u
#endif

/**
 * @brief Fixed sequencer program word zero.
 */
#ifndef CNOR_DB2010_PDI_PROGRAM_0
#    define CNOR_DB2010_PDI_PROGRAM_0 0x00091d1fu
#endif

/**
 * @brief Fixed sequencer program word one.
 */
#ifndef CNOR_DB2010_PDI_PROGRAM_1
#    define CNOR_DB2010_PDI_PROGRAM_1 0x9990201fu
#endif

/**
 * @brief Fixed sequencer program word two.
 */
#ifndef CNOR_DB2010_PDI_PROGRAM_2
#    define CNOR_DB2010_PDI_PROGRAM_2 0x999c281fu
#endif

/**
 * @brief Sequencer word three before inserting packet length.
 */
#ifndef CNOR_DB2010_PDI_PROGRAM_3
#    define CNOR_DB2010_PDI_PROGRAM_3 0x00009817u
#endif

/**
 * @brief Fixed sequencer program word four.
 */
#ifndef CNOR_DB2010_PDI_PROGRAM_4
#    define CNOR_DB2010_PDI_PROGRAM_4 0x05150517u
#endif

/**
 * @brief Fixed sequencer program word five.
 */
#ifndef CNOR_DB2010_PDI_PROGRAM_5
#    define CNOR_DB2010_PDI_PROGRAM_5 0x001ff817u
#endif

/**
 * @brief Fixed sequencer program word six.
 */
#ifndef CNOR_DB2010_PDI_PROGRAM_6
#    define CNOR_DB2010_PDI_PROGRAM_6 0x0000081fu
#endif

/**
 * @brief Packet length field bit offset in program word three.
 */
#ifndef CNOR_DB2010_PDI_LENGTH_SHIFT
#    define CNOR_DB2010_PDI_LENGTH_SHIFT 16u
#endif

#if CNOR_DB2010_PDI_PACKET_BYTES != 24u || CNOR_DB2010_PDI_DATA_WORDS != 6u ||                     \
    CNOR_DB2010_PDI_WORD_BYTES != 4u
#    error "PDI packet geometry is fixed by the modeled hardware"
#endif
#endif
