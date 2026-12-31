/**
 * @file
 * @brief Wake the reading task from the serial interrupt and hand out queued bytes.
 */
#include "targets/qemu/console/source.h"
#include "cnor/event.h"
#include "cnor/scheduler.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Wake the reading task from the serial interrupt.
 * @param[in,out] context Live source.
 */
static void
notify(void *context)
{
    cnor_qemu_source_t *source = context;
    if (!cnor_scheduler_signal(source->scheduler, &source->readable))
    {
        source->failed = lh_bool_true;
    }
}

/**
 * @brief Provide queued bytes, serialized with the serial interrupt.
 * @param[in,out] context Live source.
 * @param[out] data Writable buffer.
 * @param[in] capacity Buffer size in bytes.
 * @param[out] size Number of delivered bytes.
 * @return Status of the queue.
 */
static cnor_console_reader_status_t
provide(void *context, char *data, lh_usize_t capacity, lh_usize_t *size)
{
    cnor_qemu_source_t *source = context;
    lh_bool_t enabled = source->mask->enabled();
    source->mask->disable();
    cnor_console_reader_status_t status =
        cnor_console_input_read(&source->input, data, capacity, size);
    if (enabled)
    {
        source->mask->enable();
    }
    return status;
}

lh_bool_t
cnor_qemu_source_init(cnor_qemu_source_t *source, char *slots, lh_usize_t capacity,
                      cnor_scheduler_t *scheduler, const cnor_irq_mask_backend_t *mask)
{
    source->scheduler = scheduler;
    source->mask = mask;
    source->failed = lh_bool_false;
    source->sink.input = &source->input;
    source->sink.notify = notify;
    source->sink.context = source;
    source->reader.read = provide;
    source->reader.context = source;
    return cnor_console_input_init(&source->input, slots, capacity) &&
           cnor_event_init(&source->readable);
}
