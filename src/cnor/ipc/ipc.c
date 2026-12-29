/**
 * @file
 * @brief Bounded FIFO mailbox with explicit receiver ownership.
 */
#include "cnor/ipc.h"

bool
cnor_ipc_init(cnor_ipc_t *mailbox, uint32_t receiver, cnor_ipc_message_t *slots, size_t capacity)
{
    if (!mailbox || !receiver || !slots || !capacity)
    {
        return false;
    }
    mailbox->receiver = receiver;
    mailbox->slots = slots;
    mailbox->capacity = capacity;
    mailbox->head = 0;
    mailbox->count = 0;
    return true;
}

bool
cnor_ipc_send(cnor_ipc_t *mailbox, uint32_t sender, uint32_t value)
{
    if (!mailbox || !sender || mailbox->count >= mailbox->capacity)
    {
        return false;
    }
    size_t remaining = mailbox->capacity - mailbox->head;
    size_t tail =
        mailbox->count < remaining ? mailbox->head + mailbox->count : mailbox->count - remaining;
    mailbox->slots[tail].sender = sender;
    mailbox->slots[tail].value = value;
    ++mailbox->count;
    return true;
}

bool
cnor_ipc_receive(cnor_ipc_t *mailbox, uint32_t receiver, cnor_ipc_message_t *message)
{
    if (!mailbox || !receiver || receiver != mailbox->receiver || !message || !mailbox->count)
    {
        return false;
    }
    *message = mailbox->slots[mailbox->head];
    if (++mailbox->head == mailbox->capacity)
    {
        mailbox->head = 0;
    }
    --mailbox->count;
    return true;
}
