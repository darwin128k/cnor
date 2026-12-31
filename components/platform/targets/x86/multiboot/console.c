/**
 * @file
 * @brief Connect the first serial port interrupt to the common console probe.
 */
#include "targets/x86/multiboot/console.h"
#include "adapters/hardware/x86/irq/pic.h"
#include "adapters/hardware/x86/irq/register.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Empty the receiver and announce its bytes.
 * @param[in,out] context Live receiver state.
 * @param[in] source Delivered interrupt source.
 */
static void
serial_irq(void *context, lh_u32_t source)
{
    (void)source;
    cnor_qemu_x86_console_t *console = context;
    cnor_x86_uart_receive(console->uart, console->sink->input);
    console->sink->notify(console->sink->context);
}

/**
 * @brief Bind the interrupt, open its route and let the UART raise it.
 * @param[in,out] context Receiver state.
 * @param[in] sink Destination, live until the receiver stops.
 * @return true when receiving, false with nothing bound.
 */
static lh_bool_t
start(void *context, const cnor_qemu_sink_t *sink)
{
    cnor_qemu_x86_console_t *console = context;
    cnor_irq_dispatcher_t *dispatcher = &console->clock->dispatcher;
    if (!cnor_irq_bind(dispatcher, CNOR_X86_SERIAL_IRQ, serial_irq, console))
    {
        return lh_bool_false;
    }
    console->sink = sink;
    if (!cnor_x86_pic_serial_route(dispatcher, lh_bool_true))
    {
        (void)cnor_irq_unbind(dispatcher, CNOR_X86_SERIAL_IRQ);
        console->sink = lh_null;
        return lh_bool_false;
    }
    cnor_x86_uart_receive_enable(console->uart, lh_bool_true);
    return lh_bool_true;
}

/**
 * @brief Close the route before the UART withdraws its request.
 * @param[in,out] context Receiving state.
 */
static void
stop(void *context)
{
    cnor_qemu_x86_console_t *console = context;
    cnor_irq_dispatcher_t *dispatcher = &console->clock->dispatcher;
    (void)cnor_x86_pic_serial_route(dispatcher, lh_bool_false);
    cnor_x86_uart_receive_enable(console->uart, lh_bool_false);
    (void)cnor_irq_unbind(dispatcher, CNOR_X86_SERIAL_IRQ);
    console->sink = lh_null;
}

cnor_qemu_serial_t
cnor_qemu_x86_console_serial(cnor_qemu_x86_console_t *console)
{
    cnor_qemu_serial_t serial = {start, stop, console};
    return serial;
}
