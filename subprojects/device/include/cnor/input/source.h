/**
 * @file
 * @brief Native nonblocking input provider independent of board and transport.
 */
#ifndef CNOR_INPUT_SOURCE_H
#define CNOR_INPUT_SOURCE_H

#include "cnor/input/source/poll.h"

/**
 * @brief Service identity for normalized input events.
 */
#ifndef CNOR_INPUT_SOURCE_CONTRACT
#    define CNOR_INPUT_SOURCE_CONTRACT "cnor.input.source"

#endif /* CNOR_INPUT_SOURCE_CONTRACT */
/**
 * @brief Native input source interface version.
 */
#ifndef CNOR_INPUT_SOURCE_VERSION
#    define CNOR_INPUT_SOURCE_VERSION 1u

#endif /* CNOR_INPUT_SOURCE_VERSION */

/**
 * @brief Borrowed input interface, valid while its provider lease is retained.
 * The consumer may poll events but never accesses provider-owned fields.
 */
struct cnor_input_source
{
    /**
     * @brief Required nonblocking event reader.
     */
    cnor_input_source_poll_fn_t poll;
    /**
     * @brief Provider-owned state passed to the reader.
     */
    void *context;
};
/**
 * @brief Alias for the input provider interface.
 */
typedef struct cnor_input_source cnor_input_source_t;

#endif /* CNOR_INPUT_SOURCE_H */
