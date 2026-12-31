/**
 * @file
 * @brief Memory Stick transport packet contract, independent of host controller.
 */
#ifndef CNOR_FS_MSTICK_TRANSPORT_H
#define CNOR_FS_MSTICK_TRANSPORT_H

#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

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
typedef lh_bool_t (*cnor_fs_mstick_exchange_fn_t)(void *context, lh_uint8_t tpc,
                                                  const lh_uint8_t *tx, lh_uint8_t *rx,
                                                  lh_size_t bytes);

/**
 * @brief Borrowed synchronous card transport.
 */
struct cnor_fs_mstick_transport
{
    /**
     * @brief Required packet exchange callback.
     */
    cnor_fs_mstick_exchange_fn_t exchange;
    /**
     * @brief Borrowed exclusive controller state.
     */
    void *context;
};
/**
 * @brief Alias for one powered card transport.
 */
typedef struct cnor_fs_mstick_transport cnor_fs_mstick_transport_t;

#endif /* CNOR_FS_MSTICK_TRANSPORT_H */
