/**
 * @file
 * @brief Configure and acknowledge the PC's legacy interrupt controller.
 */
#include "adapters/hardware/x86/irq/pic.h"
#include "adapters/hardware/x86/interrupt/table.h"
#include "adapters/hardware/x86/irq/register.h"
#include "adapters/hardware/x86/port.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Active dispatcher for this single-CPU interrupt bridge.
 */
static cnor_irq_dispatcher_t *current_dispatcher;

/**
 * @brief Optional hook invoked only after IRQ completion.
 */
static cnor_irq_post_fn_t post_hook;

/**
 * @brief Borrowed post-delivery hook state.
 */
static void *post_context;

cnor_bool_t
cnor_x86_irq0_prepare(void)
{
    return cnor_x86_interrupt_gate(CNOR_X86_PIC_MASTER_VECTOR, cnor_x86_irq0_entry);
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

void
cnor_x86_pic_complete(void *context, cnor_uint32_t source)
{
    (void)context;
    if (source == CNOR_X86_PIT_IRQ)
    {
        cnor_x86_port_write8(CNOR_X86_PIC_MASTER_COMMAND, CNOR_X86_PIC_EOI);
    }
}

void
cnor_x86_pic_detach(void)
{
    cnor_x86_port_write8(CNOR_X86_PIC_MASTER_DATA, CNOR_X86_PIC_MASK_ALL);
    cnor_x86_port_write8(CNOR_X86_PIC_SLAVE_DATA, CNOR_X86_PIC_MASK_ALL);
    current_dispatcher = CNOR_NULL;
    cnor_x86_pic_post_detach();
}

cnor_bool_t
cnor_x86_pic_post_attach(cnor_irq_post_fn_t hook, void *context)
{
    if (!current_dispatcher || !hook || post_hook)
    {
        return CNOR_FALSE;
    }
    post_hook = hook;
    post_context = context;
    return CNOR_TRUE;
}

void
cnor_x86_pic_post_detach(void)
{
    post_hook = CNOR_NULL;
    post_context = CNOR_NULL;
}

cnor_bool_t
cnor_x86_irq0_dispatch_user(void)
{
    return current_dispatcher && cnor_irq_dispatch(current_dispatcher, CNOR_X86_PIT_IRQ);
}

cnor_bool_t
cnor_x86_irq0_dispatch(void)
{
    cnor_bool_t delivered = cnor_x86_irq0_dispatch_user();
    if (delivered && post_hook)
    {
        post_hook(post_context);
    }
    return delivered;
}
