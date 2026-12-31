/**
 * @file
 * @brief Wake a sleeping task by serial interrupts and match one host line.
 */
#include "targets/qemu/console.h"
#include "targets/qemu/stack.h"
#include "targets/qemu/console/source.h"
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
     * @brief Queue, notification and reader of the serial port.
     */
    cnor_qemu_source_t source;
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
            console->source.reader.read(console->source.reader.context, data, sizeof(data), &size);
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
            !control->wait(control->context, &console->source.readable))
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
    console.length = 0;
    if (!cnor_scheduler_init(&scheduler, &slot, 1u) ||
        !cnor_qemu_source_init(&console.source, bytes, sizeof(bytes), &scheduler, runtime->mask) ||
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
    lh_bool_t started = ok && serial->start(serial->context, &console.source.sink);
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
        ok = ok && !console.source.failed && !runtime->mask->enabled();
    }
    if (started)
    {
        serial->stop(serial->context);
    }
    return cnor_qemu_stack_release(physical, &stack) && ok;
}
