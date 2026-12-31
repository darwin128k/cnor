/**
 * @file
 * @brief Common console input probe: a task sleeps until a serial interrupt.
 */
#ifndef CNOR_QEMU_CONSOLE_PROBE_H
#define CNOR_QEMU_CONSOLE_PROBE_H

#include "targets/qemu/console/serial.h"
#include "targets/qemu/runtime.h"
#include "cnor/console/writer.h"
#include "lh/core/bool.h"

/**
 * @brief Line that the host sends to finish the probe.
 */
#ifndef CNOR_QEMU_CONSOLE_LINE
#    define CNOR_QEMU_CONSOLE_LINE "cnor console input"
#endif /* CNOR_QEMU_CONSOLE_LINE */

/**
 * @brief Notice printed when the task sleeps and the port starts to receive.
 */
#ifndef CNOR_QEMU_CONSOLE_READY_MESSAGE
#    define CNOR_QEMU_CONSOLE_READY_MESSAGE "CNOR console: ready\n"
#endif /* CNOR_QEMU_CONSOLE_READY_MESSAGE */

/**
 * @brief Input queue size in bytes, enough for the whole host message.
 */
#ifndef CNOR_QEMU_CONSOLE_CAPACITY
#    define CNOR_QEMU_CONSOLE_CAPACITY 256u
#endif /* CNOR_QEMU_CONSOLE_CAPACITY */

/**
 * @brief Bytes taken by one read, small enough to need several.
 */
#ifndef CNOR_QEMU_CONSOLE_CHUNK
#    define CNOR_QEMU_CONSOLE_CHUNK 8u
#endif /* CNOR_QEMU_CONSOLE_CHUNK */

/**
 * @brief Longest line that can match; the rest of a longer one is ignored.
 */
#ifndef CNOR_QEMU_CONSOLE_LINE_CAPACITY
#    define CNOR_QEMU_CONSOLE_LINE_CAPACITY 32u
#endif /* CNOR_QEMU_CONSOLE_LINE_CAPACITY */

/**
 * @brief Bound the idle returns while waiting for the host, timer ones included.
 */
#ifndef CNOR_QEMU_CONSOLE_MAX_IDLE
#    define CNOR_QEMU_CONSOLE_MAX_IDLE 1000u
#endif /* CNOR_QEMU_CONSOLE_MAX_IDLE */

/**
 * @brief Read one expected line through the reader contract.
 * @param[in,out] physical Initialized allocator of identity-accessible stacks.
 * @param[in] runtime Borrowed common runtime binding with IRQs masked.
 * @param[in] serial Board serial receiver, stopped on entry and return.
 * @param[in] writer Console for the ready notice.
 * @return true when serial interrupts woke the task and the line arrived.
 */
lh_bool_t
cnor_qemu_console_probe(cnor_physical_t *physical, const cnor_qemu_runtime_t *runtime,
                        const cnor_qemu_serial_t *serial, const cnor_console_writer_t *writer);

#endif /* CNOR_QEMU_CONSOLE_PROBE_H */
