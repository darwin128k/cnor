/**
 * @file
 * @brief Synchronous native DB2010 PDI packet transport.
 */
#ifndef CNOR_DB2010_PDI_H
#define CNOR_DB2010_PDI_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Program the modeled PIO sequencer with delivery quiescent.
 * @param[in] base Mapped and aligned PDI base.
 * @return true if the transport became ready.
 */
cnor_bool_t
cnor_db2010_pdi_init(cnor_uintptr_t base);

/**
 * @brief Wait for an outstanding PIO packet with a bounded poll.
 * @param[in] base Mapped PDI register bank.
 * @return true when idle, false on timeout.
 */
cnor_bool_t
cnor_db2010_pdi_wait(cnor_uintptr_t base);

/**
 * @brief Submit one packet and wait until all bytes have been consumed.
 * @param[in] base Mapped PDI register bank.
 * @param[in] bytes Readable packet bytes.
 * @param[in] count Number of bytes.
 * @param[in] data_bits Bit i selects data rather than command for byte i.
 * @return true on successful synchronous transfer, false on invalid packet or timeout.
 */
cnor_bool_t
cnor_db2010_pdi_send(cnor_uintptr_t base, const cnor_uint8_t *bytes, cnor_size_t count,
                     cnor_uint32_t data_bits);

#endif /* CNOR_DB2010_PDI_H */
