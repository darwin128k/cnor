/**
 * @file
 * @brief Reverse-word, high-byte-first PDI packet encoding.
 */
#include "adapters/hardware/db2010/pdi/packet.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_db2010_pdi_pack(cnor_db2010_pdi_packet_t *packet, const lh_u8_t *bytes, lh_usize_t count,
                     lh_u32_t data_bits)
{
    if (!packet || !bytes || !count || count > CNOR_DB2010_PDI_PACKET_BYTES || (data_bits >> count))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < CNOR_DB2010_PDI_DATA_WORDS; ++i)
    {
        packet->data[i] = 0;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        lh_usize_t reverse = count - 1u - i;
        lh_usize_t word = reverse / CNOR_DB2010_PDI_WORD_BYTES;
        lh_usize_t shift = CNOR_DB2010_PDI_BYTE_BITS *
                           (CNOR_DB2010_PDI_WORD_BYTES - 1u - reverse % CNOR_DB2010_PDI_WORD_BYTES);
        packet->data[word] |= (lh_u32_t)bytes[i] << shift;
    }
    packet->mask = data_bits << (CNOR_DB2010_PDI_MASK_BITS - count);
    packet->words = (count + CNOR_DB2010_PDI_WORD_BYTES - 1u) / CNOR_DB2010_PDI_WORD_BYTES;
    return lh_bool_true;
}
