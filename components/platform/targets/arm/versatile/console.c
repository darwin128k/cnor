/**
 * @file
 * @brief Connect the first PL011 interrupt to the common console probe.
 */
#include "targets/arm/versatile/console.h"
#include "targets/arm/versatile/layout.h"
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
    cnor_versatile_console_t *console = context;
    cnor_pl011_receive(console->uart, console->sink->input);
    console->sink->notify(console->sink->context);
}

/**
 * @brief Bind the interrupt, take what has arrived and let the UART raise more.
 * @param[in,out] context Receiver state.
 * @param[in] sink Destination, live until the receiver stops.
 * @return true when receiving, false with nothing bound.
 */
static lh_bool_t
start(void *context, const cnor_qemu_sink_t *sink)
{
    cnor_versatile_console_t *console = context;
    cnor_versatile_clock_t *clock = console->clock;
    if (!cnor_irq_bind(&clock->dispatcher, CNOR_VERSATILE_UART_SOURCE, serial_irq, console))
    {
        return lh_bool_false;
    }
    console->sink = sink;
    if (!cnor_pl190_route(&clock->controller, CNOR_VERSATILE_UART_SOURCE, lh_bool_true))
    {
        (void)cnor_irq_unbind(&clock->dispatcher, CNOR_VERSATILE_UART_SOURCE);
        console->sink = lh_null;
        return lh_bool_false;
    }
    serial_irq(console, CNOR_VERSATILE_UART_SOURCE);
    cnor_pl011_receive_enable(console->uart, lh_bool_true);
    return lh_bool_true;
}

/**
 * @brief Stop the UART request and release its interrupt source.
 * @param[in,out] context Receiving state.
 */
static void
stop(void *context)
{
    cnor_versatile_console_t *console = context;
    cnor_versatile_clock_t *clock = console->clock;
    cnor_pl011_receive_enable(console->uart, lh_bool_false);
    (void)cnor_pl190_route(&clock->controller, CNOR_VERSATILE_UART_SOURCE, lh_bool_false);
    (void)cnor_irq_unbind(&clock->dispatcher, CNOR_VERSATILE_UART_SOURCE);
    console->sink = lh_null;
}

cnor_qemu_serial_t
cnor_versatile_console_serial(cnor_versatile_console_t *console)
{
    cnor_qemu_serial_t serial = {start, stop, console};
    return serial;
}
