/**
 * @file
 * @brief Connect a serial receiver to a console reader that a task can wait for.
 */
#ifndef CNOR_QEMU_CONSOLE_SOURCE_H
#define CNOR_QEMU_CONSOLE_SOURCE_H

#include "targets/qemu/console/sink.h"
#include "cnor/console/input.h"
#include "cnor/console/reader.h"
#include "cnor/event/state.h"
#include "cnor/irq/mask/backend.h"
#include "cnor/scheduler/state.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Queue between the serial interrupt and the reading task.
 */
struct cnor_qemu_source
{
    /**
     * @brief Received bytes.
     */
    cnor_console_input_t input;
    /**
     * @brief Readable notification of the task.
     */
    cnor_event_t readable;
    /**
     * @brief Scheduler of the waiting task.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Native mask that serializes the reader with the interrupt.
     */
    const cnor_irq_mask_backend_t *mask;
    /**
     * @brief Whether a notification could not be delivered.
     */
    volatile lh_bool_t failed;
    /**
     * @brief Destination for the serial receiver.
     */
    cnor_qemu_sink_t sink;
    /**
     * @brief Reader for the task.
     */
    cnor_console_reader_t reader;
};
/**
 * @brief Alias for a console input source.
 */
typedef struct cnor_qemu_source cnor_qemu_source_t;

/**
 * @brief Prepare an empty source with its sink and its reader.
 * @param[out] source Stable storage, live until the receiver has stopped.
 * @param[out] slots Borrowed queue storage.
 * @param[in] capacity Queue size in bytes.
 * @param[in,out] scheduler Initialized scheduler of the reading task.
 * @param[in] mask Native interrupt mask.
 * @return true on valid input.
 */
lh_bool_t
cnor_qemu_source_init(cnor_qemu_source_t *source, char *slots, lh_usize_t capacity,
                      cnor_scheduler_t *scheduler, const cnor_irq_mask_backend_t *mask);

#endif /* CNOR_QEMU_CONSOLE_SOURCE_H */
