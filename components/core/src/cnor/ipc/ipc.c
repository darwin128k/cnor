/**
 * @file
 * @brief Bounded FIFO mailbox with explicit receiver ownership.
 */
#include "cnor/ipc.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_ipc_init(cnor_ipc_t *mailbox, lh_u32_t receiver, cnor_ipc_message_t *slots,
              lh_usize_t capacity)
{
    if (!mailbox || !receiver || !slots || !capacity)
    {
        return lh_bool_false;
    }
    mailbox->receiver = receiver;
    mailbox->slots = slots;
    mailbox->capacity = capacity;
    mailbox->head = 0;
    mailbox->count = 0;
    return lh_bool_true;
}

lh_bool_t
cnor_ipc_send(cnor_ipc_t *mailbox, lh_u32_t sender, lh_u32_t value)
{
    if (!mailbox || !sender || mailbox->count >= mailbox->capacity)
    {
        return lh_bool_false;
    }
    lh_usize_t remaining = mailbox->capacity - mailbox->head;
    lh_usize_t tail =
        mailbox->count < remaining ? mailbox->head + mailbox->count : mailbox->count - remaining;
    mailbox->slots[tail].sender = sender;
    mailbox->slots[tail].value = value;
    ++mailbox->count;
    return lh_bool_true;
}

lh_bool_t
cnor_ipc_receive(cnor_ipc_t *mailbox, lh_u32_t receiver, cnor_ipc_message_t *message)
{
    if (!mailbox || !receiver || receiver != mailbox->receiver || !message || !mailbox->count)
    {
        return lh_bool_false;
    }
    *message = mailbox->slots[mailbox->head];
    if (++mailbox->head == mailbox->capacity)
    {
        mailbox->head = 0;
    }
    --mailbox->count;
    return lh_bool_true;
}
