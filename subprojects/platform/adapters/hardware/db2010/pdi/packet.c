/**
 * @file
 * @brief Reverse-word, high-byte-first PDI packet encoding.
 */
#include "adapters/hardware/db2010/pdi/packet.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_db2010_pdi_pack(cnor_db2010_pdi_packet_t *packet, const cnor_uint8_t *bytes, cnor_size_t count,
                     cnor_uint32_t data_bits)
{
    if (!packet || !bytes || !count || count > CNOR_DB2010_PDI_PACKET_BYTES || (data_bits >> count))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < CNOR_DB2010_PDI_DATA_WORDS; ++i)
    {
        packet->data[i] = 0;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        cnor_size_t reverse = count - 1u - i;
        cnor_size_t word = reverse / CNOR_DB2010_PDI_WORD_BYTES;
        cnor_size_t shift = CNOR_DB2010_PDI_BYTE_BITS * (CNOR_DB2010_PDI_WORD_BYTES - 1u -
                                                         reverse % CNOR_DB2010_PDI_WORD_BYTES);
        packet->data[word] |= (cnor_uint32_t)bytes[i] << shift;
    }
    packet->mask = data_bits << (CNOR_DB2010_PDI_MASK_BITS - count);
    packet->words = (count + CNOR_DB2010_PDI_WORD_BYTES - 1u) / CNOR_DB2010_PDI_WORD_BYTES;
    return CNOR_TRUE;
}
