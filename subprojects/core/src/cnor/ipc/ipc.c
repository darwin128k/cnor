/**
 * @file
 * @brief Bounded FIFO mailbox with explicit receiver ownership.
 */
#include "cnor/ipc.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_ipc_init(cnor_ipc_t *mailbox, cnor_uint32_t receiver, cnor_ipc_message_t *slots,
              cnor_size_t capacity)
{
    if (!mailbox || !receiver || !slots || !capacity)
    {
        return CNOR_FALSE;
    }
    mailbox->receiver = receiver;
    mailbox->slots = slots;
    mailbox->capacity = capacity;
    mailbox->head = 0;
    mailbox->count = 0;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_ipc_send(cnor_ipc_t *mailbox, cnor_uint32_t sender, cnor_uint32_t value)
{
    if (!mailbox || !sender || mailbox->count >= mailbox->capacity)
    {
        return CNOR_FALSE;
    }
    cnor_size_t remaining = mailbox->capacity - mailbox->head;
    cnor_size_t tail =
        mailbox->count < remaining ? mailbox->head + mailbox->count : mailbox->count - remaining;
    mailbox->slots[tail].sender = sender;
    mailbox->slots[tail].value = value;
    ++mailbox->count;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_ipc_receive(cnor_ipc_t *mailbox, cnor_uint32_t receiver, cnor_ipc_message_t *message)
{
    if (!mailbox || !receiver || receiver != mailbox->receiver || !message || !mailbox->count)
    {
        return CNOR_FALSE;
    }
    *message = mailbox->slots[mailbox->head];
    if (++mailbox->head == mailbox->capacity)
    {
        mailbox->head = 0;
    }
    --mailbox->count;
    return CNOR_TRUE;
}
