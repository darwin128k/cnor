/**
 * @file
 * @brief Wake a sleeping task by serial interrupts and match one host line.
 */
#include "targets/qemu/console.h"
#include "targets/qemu/stack.h"
#include "cnor/console/input.h"
#include "cnor/console/reader.h"
#include "cnor/event.h"
#include "cnor/scheduler.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Shared state of the provider, the interrupt and the reading task.
 */
struct cnor_qemu_console
{
    /**
     * @brief Queue between the serial interrupt and the task.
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
     * @brief Reader given to the task.
     */
    cnor_console_reader_t reader;
    /**
     * @brief Whether a notification could not be delivered.
     */
    volatile lh_bool_t failed;
    /**
     * @brief Bytes of the current line.
     */
    char line[CNOR_QEMU_CONSOLE_LINE_CAPACITY];
    /**
     * @brief Length of the current line, longer than its storage for a cut one.
     */
    lh_usize_t length;
};
/**
 * @brief Alias for the probe state.
 */
typedef struct cnor_qemu_console cnor_qemu_console_t;

/**
 * @brief Wake the reading task from the serial interrupt.
 * @param[in,out] context Live probe state.
 */
static void
notify(void *context)
{
    cnor_qemu_console_t *console = context;
    if (!cnor_scheduler_signal(console->scheduler, &console->readable))
    {
        console->failed = lh_bool_true;
    }
}

/**
 * @brief Provide queued bytes, serialized with the serial interrupt.
 * @param[in,out] context Live probe state.
 * @param[out] data Writable buffer.
 * @param[in] capacity Buffer size in bytes.
 * @param[out] size Number of delivered bytes.
 * @return Status of the queue.
 */
static cnor_console_reader_status_t
provide(void *context, char *data, lh_usize_t capacity, lh_usize_t *size)
{
    cnor_qemu_console_t *console = context;
    lh_bool_t enabled = console->mask->enabled();
    console->mask->disable();
    cnor_console_reader_status_t status =
        cnor_console_input_read(&console->input, data, capacity, size);
    if (enabled)
    {
        console->mask->enable();
    }
    return status;
}

/**
 * @brief Compare the collected line with the expected one.
 * @param[in] console Live probe state.
 * @return true on an exact match.
 */
static lh_bool_t
line_matches(const cnor_qemu_console_t *console)
{
    static const char expected[] = CNOR_QEMU_CONSOLE_LINE;
    if (console->length != sizeof(expected) - 1u)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < console->length; ++i)
    {
        if (console->line[i] != expected[i])
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

/**
 * @brief Collect lines from the reader until the expected one arrives.
 * @param[in,out] context Live probe state.
 * @param[in] control Task controls with event operations enabled.
 * @return true after the expected line, false on a failed read or wait.
 */
static lh_bool_t
read_entry(void *context, const cnor_task_control_t *control)
{
    cnor_qemu_console_t *console = context;
    for (;;)
    {
        char data[CNOR_QEMU_CONSOLE_CHUNK];
        lh_usize_t size = 0;
        cnor_console_reader_status_t status =
            console->reader.read(console->reader.context, data, sizeof(data), &size);
        if (status == CNOR_CONSOLE_READER_INVALID)
        {
            return lh_bool_false;
        }
        if (status == CNOR_CONSOLE_READER_LOST)
        {
            /* The line has a hole: it must not match. */
            console->length = sizeof(console->line) + 1u;
        }
        for (lh_usize_t i = 0; i < size; ++i)
        {
            if (data[i] == '\n')
            {
                if (line_matches(console))
                {
                    return lh_bool_true;
                }
                console->length = 0;
            }
            else if (console->length < sizeof(console->line))
            {
                console->line[console->length] = data[i];
                ++console->length;
            }
            else
            {
                console->length = sizeof(console->line) + 1u;
            }
        }
        if (status == CNOR_CONSOLE_READER_EMPTY &&
            !control->wait(control->context, &console->readable))
        {
            return lh_bool_false;
        }
    }
}

lh_bool_t
cnor_qemu_console_probe(cnor_physical_t *physical, const cnor_qemu_runtime_t *runtime,
                        const cnor_qemu_serial_t *serial, const cnor_console_writer_t *writer)
{
    if (!physical || !runtime || !serial || !writer || runtime->mask->enabled())
    {
        return lh_bool_false;
    }
    static const char ready[] = CNOR_QEMU_CONSOLE_READY_MESSAGE;
    char bytes[CNOR_QEMU_CONSOLE_CAPACITY];
    cnor_qemu_stack_t stack;
    cnor_preempt_task_t task;
    cnor_task_slot_t slot;
    cnor_preempt_session_t session;
    cnor_scheduler_t scheduler;
    cnor_qemu_console_t console;
    console.scheduler = &scheduler;
    console.mask = runtime->mask;
    console.reader.read = provide;
    console.reader.context = &console;
    console.failed = lh_bool_false;
    console.length = 0;
    cnor_qemu_sink_t sink = {&console.input, notify, &console};
    if (!cnor_console_input_init(&console.input, bytes, sizeof(bytes)) ||
        !cnor_event_init(&console.readable) || !cnor_scheduler_init(&scheduler, &slot, 1u) ||
        !cnor_preempt_init(&session, runtime->mask, CNOR_QEMU_PREEMPT_TICKS) ||
        !cnor_qemu_stack_acquire(physical, &stack))
    {
        return lh_bool_false;
    }
    /* The port starts only when the task already sleeps: the wake is an interrupt. */
    lh_bool_t ok =
        cnor_preempt_task_init(&task, &session, runtime->stack, runtime->tasks[0],
                               runtime->hosts[0], stack.data, stack.size, read_entry, &console) &&
        cnor_preempt_bind_wait(&task, &scheduler) &&
        cnor_scheduler_add(&scheduler, cnor_preempt_resume, &task) &&
        cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_PROGRESS &&
        slot.status == CNOR_TASK_WAITING &&
        cnor_scheduler_step(&scheduler) == CNOR_SCHEDULER_WAITING &&
        writer->write(writer->context, ready, sizeof(ready) - 1u);
    lh_bool_t started = ok && serial->start(serial->context, &sink);
    ok = started;
    lh_u32_t idle = 0;
    while (ok && slot.status != CNOR_TASK_COMPLETE)
    {
        cnor_scheduler_result_t result = cnor_scheduler_step(&scheduler);
        if (result == CNOR_SCHEDULER_WAITING)
        {
            ok = idle < CNOR_QEMU_CONSOLE_MAX_IDLE;
            ++idle;
            runtime->idle();
        }
        else
        {
            ok = result == CNOR_SCHEDULER_PROGRESS;
        }
        ok = ok && !console.failed && !runtime->mask->enabled();
    }
    if (started)
    {
        serial->stop(serial->context);
    }
    return cnor_qemu_stack_release(physical, &stack) && ok;
}
