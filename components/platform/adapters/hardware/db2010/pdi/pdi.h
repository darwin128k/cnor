/**
 * @file
 * @brief Synchronous native DB2010 PDI packet transport.
 */
#ifndef CNOR_DB2010_PDI_H
#define CNOR_DB2010_PDI_H

#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/address/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Program the modeled PIO sequencer with delivery quiescent.
 * @param[in] base Mapped and aligned PDI base.
 * @return true if the transport became ready.
 */
lh_bool_t
cnor_db2010_pdi_init(lh_uintptr_t base);

/**
 * @brief Wait for an outstanding PIO packet with a bounded poll.
 * @param[in] base Mapped PDI register bank.
 * @return true when idle, false on timeout.
 */
lh_bool_t
cnor_db2010_pdi_wait(lh_uintptr_t base);

/**
 * @brief Submit one packet and wait until all bytes have been consumed.
 * @param[in] base Mapped PDI register bank.
 * @param[in] bytes Readable packet bytes.
 * @param[in] count Number of bytes.
 * @param[in] data_bits Bit i selects data rather than command for byte i.
 * @return true on successful synchronous transfer, false on invalid packet or timeout.
 */
lh_bool_t
cnor_db2010_pdi_send(lh_uintptr_t base, const lh_uint8_t *bytes, lh_size_t count,
                     lh_uint32_t data_bits);

#endif /* CNOR_DB2010_PDI_H */
