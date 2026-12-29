/**
 * @file
 * @brief Synchronous native DB2010 PDI packet transport.
 */
#ifndef CNOR_DB2010_PDI_H
#define CNOR_DB2010_PDI_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Program the modeled PIO sequencer with delivery quiescent.
 * @param[in] base Mapped and aligned PDI base.
 * @return true if the transport became ready.
 */
bool
cnor_db2010_pdi_init(uintptr_t base);

/**
 * @brief Wait for an outstanding PIO packet with a bounded poll.
 * @param[in] base Mapped PDI register bank.
 * @return true when idle, false on timeout.
 */
bool
cnor_db2010_pdi_wait(uintptr_t base);

/**
 * @brief Submit one packet and wait until all bytes have been consumed.
 * @param[in] base Mapped PDI register bank.
 * @param[in] bytes Readable packet bytes.
 * @param[in] count Number of bytes.
 * @param[in] data_bits Bit i selects data rather than command for byte i.
 * @return true on successful synchronous transfer, false on invalid packet or timeout.
 */
bool
cnor_db2010_pdi_send(uintptr_t base, const uint8_t *bytes, size_t count, uint32_t data_bits);
#endif
