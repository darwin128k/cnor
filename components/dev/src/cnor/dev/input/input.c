/**
 * @file
 * @brief Bounded input transitions with explicit loss recovery.
 */
#include "cnor/dev/input.h"
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include "lh/bool.h"

lh_bool_t
cnor_dev_input_init(cnor_dev_input_t *input, cnor_dev_input_event_t *slots, lh_size_t capacity)
{
    if (!input || !slots || !capacity || capacity > LH_SIZE_MAX / sizeof(*slots))
    {
        return LH_FALSE;
    }
    input->slots = slots;
    input->capacity = capacity;
    input->head = 0;
    input->count = 0;
    input->lost = LH_FALSE;
    return LH_TRUE;
}

lh_bool_t
cnor_dev_input_push(cnor_dev_input_t *input, const cnor_dev_input_event_t *event)
{
    if (!input || !input->slots || !input->capacity || !event ||
        event->key <= CNOR_DEV_INPUT_KEY_UNKNOWN || event->key >= CNOR_DEV_INPUT_KEY_COUNT ||
        (event->action != CNOR_DEV_INPUT_ACTION_PRESS &&
         event->action != CNOR_DEV_INPUT_ACTION_RELEASE &&
         event->action != CNOR_DEV_INPUT_ACTION_REPEAT) ||
        input->lost)
    {
        return LH_FALSE;
    }
    if (input->count == input->capacity)
    {
        input->head = 0;
        input->count = 0;
        input->lost = LH_TRUE;
        return LH_FALSE;
    }
    lh_size_t remaining = input->capacity - input->head;
    lh_size_t tail =
        input->count < remaining ? input->head + input->count : input->count - remaining;
    input->slots[tail].key = event->key;
    input->slots[tail].action = event->action;
    ++input->count;
    return LH_TRUE;
}

cnor_dev_input_status_t
cnor_dev_input_poll(cnor_dev_input_t *input, cnor_dev_input_event_t *event)
{
    if (!input || !input->slots || !input->capacity || !event)
    {
        return CNOR_DEV_INPUT_INVALID;
    }
    if (input->lost)
    {
        input->lost = LH_FALSE;
        return CNOR_DEV_INPUT_LOST;
    }
    if (!input->count)
    {
        return CNOR_DEV_INPUT_EMPTY;
    }
    event->key = input->slots[input->head].key;
    event->action = input->slots[input->head].action;
    if (++input->head == input->capacity)
    {
        input->head = 0;
    }
    --input->count;
    return CNOR_DEV_INPUT_EVENT;
}

lh_bool_t
cnor_dev_input_ready(const cnor_dev_input_t *input)
{
    return input && input->slots && input->capacity && (input->count || input->lost);
}
