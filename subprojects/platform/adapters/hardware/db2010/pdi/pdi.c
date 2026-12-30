/**
 * @file
 * @brief Implement PDI packet transfers through native register accesses.
 */
#include "adapters/hardware/db2010/pdi/pdi.h"
#include "adapters/hardware/db2010/pdi/packet.h"
#include "adapters/hardware/mmio.h"

bool
cnor_db2010_pdi_wait(uintptr_t base)
{
    for (size_t i = 0; i < CNOR_DB2010_PDI_BUSY_LIMIT; ++i)
    {
        if (!cnor_mmio_read32(base + CNOR_DB2010_PDI_STATUS))
        {
            return true;
        }
    }
    return false;
}

bool
cnor_db2010_pdi_init(uintptr_t base)
{
    if (!cnor_db2010_pdi_wait(base))
    {
        return false;
    }
    uint32_t program[] = {CNOR_DB2010_PDI_PROGRAM_0, CNOR_DB2010_PDI_PROGRAM_1,
                          CNOR_DB2010_PDI_PROGRAM_2, CNOR_DB2010_PDI_PROGRAM_3,
                          CNOR_DB2010_PDI_PROGRAM_4, CNOR_DB2010_PDI_PROGRAM_5,
                          CNOR_DB2010_PDI_PROGRAM_6};
    for (size_t i = 0; i < sizeof(program) / sizeof(program[0]); ++i)
    {
        cnor_mmio_write32(base + i * CNOR_DB2010_PDI_WORD_BYTES, program[i]);
    }
    cnor_mmio_write32(base + CNOR_DB2010_PDI_CONTROL, 0);
    cnor_mmio_write32(base + CNOR_DB2010_PDI_CONFIG, CNOR_DB2010_PDI_PACKET_CONFIG);
    return true;
}

bool
cnor_db2010_pdi_send(uintptr_t base, const uint8_t *bytes, size_t count, uint32_t data_bits)
{
    cnor_db2010_pdi_packet_t packet;
    if (!cnor_db2010_pdi_pack(&packet, bytes, count, data_bits) || !cnor_db2010_pdi_wait(base))
    {
        return false;
    }
    cnor_mmio_write32(base + 3u * CNOR_DB2010_PDI_WORD_BYTES,
                      CNOR_DB2010_PDI_PROGRAM_3 |
                          ((uint32_t)count << CNOR_DB2010_PDI_LENGTH_SHIFT));
    for (size_t i = 0; i < packet.words; ++i)
    {
        cnor_mmio_write32(base + CNOR_DB2010_PDI_DATA_ZERO - i * CNOR_DB2010_PDI_WORD_BYTES,
                          packet.data[i]);
    }
    cnor_mmio_write32(base + CNOR_DB2010_PDI_MASK, packet.mask);
    cnor_mmio_write32(base + CNOR_DB2010_PDI_TRIGGER, CNOR_DB2010_PDI_PACKET_TRIGGER);
    return cnor_db2010_pdi_wait(base);
}
