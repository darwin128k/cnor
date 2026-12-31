/**
 * @file
 * @brief Memory Stick transport packet contract, independent of host controller.
 */
#ifndef CNOR_MSTICK_TRANSPORT_H
#define CNOR_MSTICK_TRANSPORT_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Complete a single synchronous TPC packet.
 * The caller serializes access; exactly one data direction is nonnull.
 * @param[in,out] context Live powered transport.
 * @param[in] tpc Card transport protocol command.
 * @param[in] tx Write payload or null for a read.
 * @param[out] rx Read payload or null for a write.
 * @param[in] bytes Packet length in bytes, nonzero.
 * @return true on complete transfer; a failed receive may be partial.
 */
typedef cnor_bool_t (*cnor_mstick_exchange_fn_t)(void *context, cnor_uint8_t tpc,
                                                 const cnor_uint8_t *tx, cnor_uint8_t *rx,
                                                 cnor_size_t bytes);

/**
 * @brief Borrowed synchronous card transport.
 */
struct cnor_mstick_transport
{
    /**
     * @brief Required packet exchange callback.
     */
    cnor_mstick_exchange_fn_t exchange;
    /**
     * @brief Borrowed exclusive controller state.
     */
    void *context;
};
/**
 * @brief Alias for one powered card transport.
 */
typedef struct cnor_mstick_transport cnor_mstick_transport_t;

#endif /* CNOR_MSTICK_TRANSPORT_H */
