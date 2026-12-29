/**
 * @file
 * @brief Polling PL011 serial backend.
 */
#ifndef CNOR_ARM_PL011_H
#define CNOR_ARM_PL011_H
#include "cnor/console/writer.h"
#include <stdint.h>

/**
 * @brief One memory-mapped serial instance.
 */
struct cnor_pl011
{
    /**
     * @brief Native register base address.
     */
    uintptr_t base;
};
/**
 * @brief Alias for PL011 state.
 */
typedef struct cnor_pl011 cnor_pl011_t;

/**
 * @brief Configure polling UART with board-supplied baud divisors.
 * @param[in,out] uart Valid borrowed UART state.
 * @param[in] integer Integer baud divisor.
 * @param[in] fraction Fractional divisor in 1/64 units.
 */
void
cnor_pl011_init(cnor_pl011_t *uart, uint32_t integer, uint32_t fraction);

/**
 * @brief Write serial bytes using bounded transmit polling.
 * @param[in,out] context Initialized UART state.
 * @param[in] data Readable data.
 * @param[in] size Byte count.
 * @return true on success, false for invalid input or timeout.
 */
bool
cnor_pl011_write(void *context, const char *data, size_t size);
#endif
