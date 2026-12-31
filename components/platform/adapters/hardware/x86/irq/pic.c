/**
 * @file
 * @brief Configure and acknowledge the PC's legacy interrupt controller.
 */
#include "adapters/hardware/x86/irq/pic.h"
#include "adapters/hardware/x86/interrupt/table.h"
#include "adapters/hardware/x86/irq/register.h"
#include "adapters/hardware/x86/port.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Active dispatcher for this single-CPU interrupt bridge.
 */
static cnor_irq_dispatcher_t *current_dispatcher;

/**
 * @brief Optional hook invoked only after timer completion.
 */
static cnor_irq_post_fn_t post_hook;

/**
 * @brief Borrowed post-delivery hook state.
 */
static void *post_context;

lh_bool_t
cnor_x86_irq_prepare(void)
{
    return cnor_x86_interrupt_gate(CNOR_X86_PIC_MASTER_VECTOR + CNOR_X86_PIT_IRQ,
                                   cnor_x86_irq_timer_entry) &&
           cnor_x86_interrupt_gate(CNOR_X86_PIC_MASTER_VECTOR + CNOR_X86_SERIAL_IRQ,
                                   cnor_x86_irq_serial_entry);
}

void
cnor_x86_pic_prepare(cnor_irq_dispatcher_t *dispatcher)
{
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, CNOR_X86_PIC_MASK_ALL);
    cnor_x86_port_write8(CNOR_X86_PIC_SLAVE_DATA, CNOR_X86_PIC_MASK_ALL);
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_COMMAND, CNOR_X86_PIC_ICW1);
    cnor_x86_port_write8(CNOR_X86_PIC_SLAVE_COMMAND, CNOR_X86_PIC_ICW1);
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, CNOR_X86_PIC_MASTER_VECTOR);
    cnor_x86_port_write8(CNOR_X86_PIC_SLAVE_DATA, CNOR_X86_PIC_SLAVE_VECTOR);
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, CNOR_X86_PIC_MASTER_CASCADE);
    cnor_x86_port_write8(CNOR_X86_PIC_SLAVE_DATA, CNOR_X86_PIC_SLAVE_CASCADE);
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, CNOR_X86_PIC_ICW4);
    cnor_x86_port_write8(CNOR_X86_PIC_SLAVE_DATA, CNOR_X86_PIC_ICW4);
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, CNOR_X86_PIC_MASK_ALL);
    cnor_x86_port_write8(CNOR_X86_PIC_SLAVE_DATA, CNOR_X86_PIC_MASK_ALL);
    current_dispatcher = dispatcher;
}

lh_bool_t
cnor_x86_pic_serial_route(const cnor_irq_dispatcher_t *dispatcher, lh_bool_t enabled)
{
    if (!dispatcher || dispatcher != current_dispatcher)
    {
        return lh_bool_false;
    }
    lh_u8_t mask = cnor_x86_port_read8(CNOR_X86_PIC_MASTER_DATA);
    lh_u8_t bit = (lh_u8_t)(1u << CNOR_X86_SERIAL_IRQ);
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, (lh_u8_t)(enabled ? mask & ~bit : mask | bit));
    return lh_bool_true;
}

void
cnor_x86_pic_complete(void *context, lh_u32_t source)
{
    (void)context;
    if (source == CNOR_X86_PIT_IRQ || source == CNOR_X86_SERIAL_IRQ)
    {
        cnor_x86_port_write8(CNOR_X86_PIC_MASTER_COMMAND, CNOR_X86_PIC_EOI);
    }
}

void
cnor_x86_pic_detach(void)
{
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, CNOR_X86_PIC_MASK_ALL);
    cnor_x86_port_write8(CNOR_X86_PIC_SLAVE_DATA, CNOR_X86_PIC_MASK_ALL);
    current_dispatcher = lh_null;
    cnor_x86_pic_post_detach();
}

lh_bool_t
cnor_x86_pic_post_attach(cnor_irq_post_fn_t hook, void *context)
{
    if (!current_dispatcher || !hook || post_hook)
    {
        return lh_bool_false;
    }
    post_hook = hook;
    post_context = context;
    return lh_bool_true;
}

void
cnor_x86_pic_post_detach(void)
{
    post_hook = lh_null;
    post_context = lh_null;
}

lh_bool_t
cnor_x86_irq_dispatch_user(lh_u32_t source)
{
    /* Only the timer consumes a scheduling quantum. */
    return current_dispatcher && cnor_irq_dispatch(current_dispatcher, source) &&
           source == CNOR_X86_PIT_IRQ;
}

lh_bool_t
cnor_x86_irq_dispatch(lh_u32_t source)
{
    lh_bool_t delivered = current_dispatcher && cnor_irq_dispatch(current_dispatcher, source);
    if (delivered && source == CNOR_X86_PIT_IRQ && post_hook)
    {
        post_hook(post_context);
    }
    return delivered;
}
