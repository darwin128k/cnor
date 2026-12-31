/**
 * @file
 * @brief Collect console bytes into edited lines.
 */
#include "targets/qemu/shell/program/line.h"
#include "targets/qemu/shell/program/print.h"
#include "targets/qemu/program/call.h"
#include "cnor/syscall/result.h"
#include "cnor/user/console/abi.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief Bytes taken from the kernel at once.
 */
#ifndef CNOR_QEMU_SHELL_CHUNK
#    define CNOR_QEMU_SHELL_CHUNK 32u
#endif /* CNOR_QEMU_SHELL_CHUNK */
/**
 * @brief Character that a terminal sends for its erase key.
 */
#ifndef CNOR_QEMU_SHELL_DELETE
#    define CNOR_QEMU_SHELL_DELETE 0x7f
#endif /* CNOR_QEMU_SHELL_DELETE */
/**
 * @brief First character of a cursor key sequence.
 */
#ifndef CNOR_QEMU_SHELL_ESCAPE
#    define CNOR_QEMU_SHELL_ESCAPE 0x1b
#endif /* CNOR_QEMU_SHELL_ESCAPE */

/**
 * @brief Progress within a cursor key sequence.
 */
enum cnor_qemu_shell_sequence
{
    /**
     * @brief Ordinary text.
     */
    CNOR_QEMU_SHELL_SEQUENCE_NONE = 0,
    /**
     * @brief The escape character has arrived.
     */
    CNOR_QEMU_SHELL_SEQUENCE_ESCAPE,
    /**
     * @brief Parameters follow until a letter or a tilde.
     */
    CNOR_QEMU_SHELL_SEQUENCE_PARAMETERS
};
/**
 * @brief Alias for the progress within a cursor key sequence.
 */
typedef enum cnor_qemu_shell_sequence cnor_qemu_shell_sequence_t;

/**
 * @brief Bytes that were taken but not used yet; they can belong to later lines.
 */
struct cnor_qemu_shell_input
{
    /**
     * @brief Taken bytes.
     */
    char data[CNOR_QEMU_SHELL_CHUNK];
    /**
     * @brief Number of taken bytes.
     */
    lh_u32_t count;
    /**
     * @brief Next unused byte.
     */
    lh_u32_t position;
    /**
     * @brief Whether the last line ended with a carriage return.
     */
    lh_bool_t returned;
};
/**
 * @brief Alias for the unused console bytes.
 */
typedef struct cnor_qemu_shell_input cnor_qemu_shell_input_t;

/**
 * @brief Take new bytes and sleep until there are some.
 * @param[in,out] input Input without unused bytes.
 * @return READY with at least one byte, LOST or CLOSED.
 */
static cnor_qemu_shell_line_t
refill(cnor_qemu_shell_input_t *input)
{
    lh_u32_t ignored;
    input->position = 0;
    input->count = 0;
    for (;;)
    {
        lh_u32_t status =
            cnor_qemu_program_call(CNOR_USER_CONSOLE_READ, (lh_u32_t)(lh_uaddr_t)input->data,
                                   sizeof(input->data), &input->count);
        if (status == CNOR_SYSCALL_OK)
        {
            return input->count ? CNOR_QEMU_SHELL_LINE_READY : CNOR_QEMU_SHELL_LINE_LOST;
        }
        if (status != CNOR_SYSCALL_UNAVAILABLE ||
            cnor_qemu_program_call(CNOR_USER_CONSOLE_WAIT, 0, 0, &ignored) != CNOR_SYSCALL_OK)
        {
            input->count = 0;
            return CNOR_QEMU_SHELL_LINE_CLOSED;
        }
    }
}

/**
 * @brief Recognize the bytes of a cursor key sequence.
 * @param[in,out] sequence Progress.
 * @param[in] byte Next byte.
 * @return true if the byte belongs to a sequence.
 */
static lh_bool_t
skip(cnor_qemu_shell_sequence_t *sequence, char byte)
{
    if (byte == CNOR_QEMU_SHELL_ESCAPE)
    {
        *sequence = CNOR_QEMU_SHELL_SEQUENCE_ESCAPE;
        return lh_bool_true;
    }
    if (*sequence == CNOR_QEMU_SHELL_SEQUENCE_ESCAPE)
    {
        *sequence = byte == '[' || byte == 'O' ? CNOR_QEMU_SHELL_SEQUENCE_PARAMETERS
                                               : CNOR_QEMU_SHELL_SEQUENCE_NONE;
        return *sequence == CNOR_QEMU_SHELL_SEQUENCE_PARAMETERS;
    }
    if (*sequence == CNOR_QEMU_SHELL_SEQUENCE_PARAMETERS)
    {
        if (byte >= '@' && byte <= '~')
        {
            *sequence = CNOR_QEMU_SHELL_SEQUENCE_NONE;
        }
        return lh_bool_true;
    }
    return lh_bool_false;
}

cnor_qemu_shell_line_t
cnor_qemu_shell_line_read(char *line)
{
    static cnor_qemu_shell_input_t input;
    cnor_qemu_shell_line_t result = CNOR_QEMU_SHELL_LINE_READY;
    cnor_qemu_shell_sequence_t sequence = CNOR_QEMU_SHELL_SEQUENCE_NONE;
    lh_usize_t length = 0;
    line[0] = '\0';
    for (;;)
    {
        if (input.position == input.count)
        {
            cnor_qemu_shell_line_t status = refill(&input);
            if (status == CNOR_QEMU_SHELL_LINE_CLOSED)
            {
                return status;
            }
            if (status == CNOR_QEMU_SHELL_LINE_LOST)
            {
                result = status;
            }
            continue;
        }
        char byte = input.data[input.position];
        ++input.position;
        lh_bool_t second = input.returned && byte == '\n';
        input.returned = byte == '\r';
        if (second)
        {
            /* The other half of a line end that was already used. */
            continue;
        }
        if (byte == '\r' || byte == '\n')
        {
            cnor_qemu_shell_print("\n");
            return result;
        }
        if (skip(&sequence, byte))
        {
            continue;
        }
        if (byte == '\b' || byte == CNOR_QEMU_SHELL_DELETE)
        {
            if (length)
            {
                --length;
                line[length] = '\0';
                cnor_qemu_shell_print("\b \b");
            }
        }
        else if (byte >= ' ' && byte <= '~')
        {
            if (length + 1u == CNOR_QEMU_SHELL_LINE_BYTES)
            {
                result = CNOR_QEMU_SHELL_LINE_LONG;
                continue;
            }
            line[length] = byte;
            ++length;
            line[length] = '\0';
            cnor_qemu_shell_print_bytes(&byte, 1u);
        }
    }
}
