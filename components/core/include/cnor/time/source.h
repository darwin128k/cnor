/**
 * @file
 * @brief Read-only logical clock interface, independent of service discovery.
 */
#ifndef CNOR_TIME_SOURCE_H
#define CNOR_TIME_SOURCE_H

#include "cnor/time/source/read.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Namespaced service identity for this native interface.
 */
#ifndef CNOR_TIME_SOURCE_CONTRACT
#    define CNOR_TIME_SOURCE_CONTRACT "cnor.time.source"

#endif /* CNOR_TIME_SOURCE_CONTRACT */

/**
 * @brief Exact native interface version.
 */
#ifndef CNOR_TIME_SOURCE_VERSION
#    define CNOR_TIME_SOURCE_VERSION 1u

#endif /* CNOR_TIME_SOURCE_VERSION */

/**
 * @brief Read-only access to a periodic delivered-tick counter.
 * This is not a wall clock; missed device deliveries need not be counted.
 */
struct cnor_time_source
{
    /**
     * @brief Nominal delivered-tick frequency in hertz.
     */
    lh_uint32_t frequency_hz;
    /**
     * @brief Required source reader.
     */
    cnor_time_read_fn_t read;
    /**
     * @brief Provider-owned state.
     */
    void *context;
};
/**
 * @brief Alias for a logical tick source interface.
 */
typedef struct cnor_time_source cnor_time_source_t;

#endif /* CNOR_TIME_SOURCE_H */
