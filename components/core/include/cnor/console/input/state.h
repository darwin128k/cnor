/**
 * @file
 * @brief Caller-owned bounded console input queue.
 */
#ifndef CNOR_CONSOLE_INPUT_STATE_H
#define CNOR_CONSOLE_INPUT_STATE_H

#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Bounded byte FIFO state, owned by the input mechanism.
 * Backends and consumers use the public operations rather than changing fields.
 */
struct cnor_console_input
{
    /**
     * @brief Borrowed writable byte storage.
     */
    char *slots;
    /**
     * @brief Storage size in bytes.
     */
    lh_usize_t capacity;
    /**
     * @brief Index of the oldest byte.
     */
    lh_usize_t head;
    /**
     * @brief Number of queued bytes.
     */
    lh_usize_t count;
    /**
     * @brief Whether bytes were lost after the queued ones.
     */
    lh_bool_t lost;
};
/**
 * @brief Alias for the bounded console input queue.
 */
typedef struct cnor_console_input cnor_console_input_t;

#endif /* CNOR_CONSOLE_INPUT_STATE_H */
