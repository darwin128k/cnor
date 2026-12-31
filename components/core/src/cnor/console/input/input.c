/**
 * @file
 * @brief Bounded console bytes with an explicit place for a loss.
 */
#include "cnor/console/input.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Test whether a queue has been initialized.
 * @param[in] input Queue or null.
 * @return true when its storage is usable.
 */
static lh_bool_t
input_valid(const cnor_console_input_t *input)
{
    return input && input->slots && input->capacity;
}

lh_bool_t
cnor_console_input_init(cnor_console_input_t *input, char *slots, lh_usize_t capacity)
{
    if (!input || !slots || !capacity)
    {
        return lh_bool_false;
    }
    input->slots = slots;
    input->capacity = capacity;
    input->head = 0;
    input->count = 0;
    input->lost = lh_bool_false;
    return lh_bool_true;
}

lh_bool_t
cnor_console_input_push(cnor_console_input_t *input, char byte)
{
    if (!input_valid(input) || input->lost)
    {
        return lh_bool_false;
    }
    if (input->count == input->capacity)
    {
        input->lost = lh_bool_true;
        return lh_bool_false;
    }
    lh_usize_t remaining = input->capacity - input->head;
    lh_usize_t tail =
        input->count < remaining ? input->head + input->count : input->count - remaining;
    input->slots[tail] = byte;
    ++input->count;
    return lh_bool_true;
}

lh_bool_t
cnor_console_input_lose(cnor_console_input_t *input)
{
    if (!input_valid(input))
    {
        return lh_bool_false;
    }
    input->lost = lh_bool_true;
    return lh_bool_true;
}

lh_bool_t
cnor_console_input_ready(const cnor_console_input_t *input)
{
    return input_valid(input) && (input->count || input->lost);
}

cnor_console_reader_status_t
cnor_console_input_read(cnor_console_input_t *input, char *data, lh_usize_t capacity,
                        lh_usize_t *size)
{
    if (!input_valid(input) || !data || !capacity || !size)
    {
        return CNOR_CONSOLE_READER_INVALID;
    }
    *size = 0;
    if (!input->count)
    {
        lh_bool_t lost = input->lost;
        input->lost = lh_bool_false;
        return lost ? CNOR_CONSOLE_READER_LOST : CNOR_CONSOLE_READER_EMPTY;
    }
    lh_usize_t taken = 0;
    while (taken < capacity && input->count)
    {
        data[taken] = input->slots[input->head];
        ++taken;
        if (++input->head == input->capacity)
        {
            input->head = 0;
        }
        --input->count;
    }
    *size = taken;
    return CNOR_CONSOLE_READER_DATA;
}
