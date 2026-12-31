/**
 * @file
 * @brief PL011 serial backend: polled output, interrupt-driven input.
 */
#ifndef CNOR_ARM_PL011_H
#define CNOR_ARM_PL011_H

#include "cnor/console/input.h"
#include "cnor/console/writer.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/addr.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief One memory-mapped serial instance.
 */
struct cnor_pl011
{
    /**
     * @brief Native register base address.
     */
    lh_uaddr_t base;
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
cnor_pl011_init(cnor_pl011_t *uart, lh_u32_t integer, lh_u32_t fraction);

/**
 * @brief Write serial bytes using bounded transmit polling.
 * @param[in,out] context Initialized UART state.
 * @param[in] data Readable data.
 * @param[in] size Byte count.
 * @return true on success, false for invalid input or timeout.
 */
lh_bool_t
cnor_pl011_write(void *context, const char *data, lh_usize_t size);

/**
 * @brief Raise an interrupt while received bytes are waiting, or stop raising it.
 * @param[in] uart Borrowed initialized UART state.
 * @param[in] enabled True to raise interrupts, false to stop.
 *
 * Take the bytes that are already in the receiver with ::cnor_pl011_receive
 * first: only an arrival raises the interrupt.
 */
void
cnor_pl011_receive_enable(const cnor_pl011_t *uart, lh_bool_t enabled);

/**
 * @brief Move every received byte to the queue from the interrupt handler.
 * @param[in] uart Borrowed initialized UART state.
 * @param[in,out] input Initialized queue, serialized by the caller.
 *
 * Emptying the receiver removes the interrupt request. A line error or an
 * overrun is recorded as a loss.
 */
void
cnor_pl011_receive(const cnor_pl011_t *uart, cnor_console_input_t *input);

#endif /* CNOR_ARM_PL011_H */
