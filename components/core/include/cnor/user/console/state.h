/**
 * @file
 * @brief Console permissions of one process.
 */
#ifndef CNOR_USER_CONSOLE_STATE_H
#define CNOR_USER_CONSOLE_STATE_H

#include "cnor/console/reader.h"
#include "cnor/console/writer.h"
#include "cnor/event/state.h"
#include "cnor/scheduler/state.h"
#include "cnor/user/memory/access.h"

/**
 * @brief Maximum bytes moved by one console call, which bounds its time in the kernel.
 */
#ifndef CNOR_USER_CONSOLE_CHUNK
#    define CNOR_USER_CONSOLE_CHUNK 64u
#endif /* CNOR_USER_CONSOLE_CHUNK */

/**
 * @brief Borrowed console directions; a missing one is not permitted.
 */
struct cnor_user_console
{
    /**
     * @brief Input, or NULL if the process may not read.
     */
    const cnor_console_reader_t *reader;
    /**
     * @brief Notification that the input provider signals after every arrival.
     */
    cnor_event_t *readable;
    /**
     * @brief Scheduler of the process and of the notification.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Output, or NULL if the process may not print.
     */
    const cnor_console_writer_t *writer;
    /**
     * @brief Checked user memory.
     */
    const cnor_user_memory_access_t *access;
};
/**
 * @brief Alias for the console permissions of one process.
 */
typedef struct cnor_user_console cnor_user_console_t;

#endif /* CNOR_USER_CONSOLE_STATE_H */
