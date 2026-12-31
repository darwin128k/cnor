/**
 * @file
 * @brief Bounded FIFO mailbox with explicit receiver ownership.
 */
#include "cnor/ipc.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"

lh_bool_t
cnor_ipc_init(cnor_ipc_t *mailbox, lh_uint32_t receiver, cnor_ipc_message_t *slots,
              lh_size_t capacity)
{
    if (!mailbox || !receiver || !slots || !capacity)
    {
        return LH_FALSE;
    }
    mailbox->receiver = receiver;
    mailbox->slots = slots;
    mailbox->capacity = capacity;
    mailbox->head = 0;
    mailbox->count = 0;
    return LH_TRUE;
}

lh_bool_t
cnor_ipc_send(cnor_ipc_t *mailbox, lh_uint32_t sender, lh_uint32_t value)
{
    if (!mailbox || !sender || mailbox->count >= mailbox->capacity)
    {
        return LH_FALSE;
    }
    lh_size_t remaining = mailbox->capacity - mailbox->head;
    lh_size_t tail =
        mailbox->count < remaining ? mailbox->head + mailbox->count : mailbox->count - remaining;
    mailbox->slots[tail].sender = sender;
    mailbox->slots[tail].value = value;
    ++mailbox->count;
    return LH_TRUE;
}

lh_bool_t
cnor_ipc_receive(cnor_ipc_t *mailbox, lh_uint32_t receiver, cnor_ipc_message_t *message)
{
    if (!mailbox || !receiver || receiver != mailbox->receiver || !message || !mailbox->count)
    {
        return LH_FALSE;
    }
    *message = mailbox->slots[mailbox->head];
    if (++mailbox->head == mailbox->capacity)
    {
        mailbox->head = 0;
    }
    --mailbox->count;
    return LH_TRUE;
}
