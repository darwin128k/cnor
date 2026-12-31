/**
 * @file
 * @brief Encode PDI data latches and register-select bits without MMIO.
 */
#ifndef CNOR_DB2010_PDI_PACKET_H
#define CNOR_DB2010_PDI_PACKET_H

#include "adapters/hardware/db2010/pdi/register.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Encoded synchronous PDI packet.
 */
struct cnor_db2010_pdi_packet
{
    /**
     * @brief Data latch words in native zero-to-five order.
     */
    cnor_uint32_t data[CNOR_DB2010_PDI_DATA_WORDS];
    /**
     * @brief Register-select bits in the hardware's top-aligned ordering.
     */
    cnor_uint32_t mask;
    /**
     * @brief Number of populated latches.
     */
    cnor_size_t words;
};
/**
 * @brief Alias for encoded packet.
 */
typedef struct cnor_db2010_pdi_packet cnor_db2010_pdi_packet_t;

/**
 * @brief Pack a byte sequence and command/data selection into hardware latches.
 * @param[out] packet Writable result, unchanged on invalid input.
 * @param[in] bytes Readable packet bytes in panel transmission order.
 * @param[in] count Number of bytes, from one to twenty-four.
 * @param[in] data_bits Bit i is one when byte i is panel data, zero for command.
 * @return true on valid encoding, false for invalid length or extra select bits.
 */
cnor_bool_t
cnor_db2010_pdi_pack(cnor_db2010_pdi_packet_t *packet, const cnor_uint8_t *bytes, cnor_size_t count,
                     cnor_uint32_t data_bits);

#endif /* CNOR_DB2010_PDI_PACKET_H */
