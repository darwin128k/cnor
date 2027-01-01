/**
 * @file
 * @brief Write text to the console of the calling program.
 */
#include "targets/qemu/shell/program/print.h"
#include "targets/qemu/program/call.h"
#include "cnor/syscall/result.h"
#include "cnor/user/console/abi.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"

void
cnor_qemu_shell_print_bytes(const char *data, lh_usize_t size)
{
    while (size)
    {
        lh_u32_t printed;
        if (cnor_qemu_program_call(CNOR_USER_CONSOLE_WRITE, (lh_u32_t)(lh_uaddr_t)data,
                                   (lh_u32_t)size, &printed) != CNOR_SYSCALL_OK)
        {
            return;
        }
        data += printed;
        size -= printed;
    }
}

void
cnor_qemu_shell_print(const char *text)
{
    lh_usize_t size = 0;
    while (text[size])
    {
        ++size;
    }
    cnor_qemu_shell_print_bytes(text, size);
}

void
cnor_qemu_shell_print_number(lh_u32_t value)
{
    /* Subtraction instead of division: the ARM926 has no instruction for it, and
     * a program links no runtime that would supply one. */
    static const lh_u32_t powers[] = {1000000000u, 100000000u, 10000000u, 1000000u, 100000u,
                                      10000u,      1000u,      100u,      10u,      1u};
    char digits[sizeof(powers) / sizeof(powers[0])];
    lh_usize_t count = 0;
    for (lh_usize_t i = 0; i < sizeof(powers) / sizeof(powers[0]); ++i)
    {
        char digit = '0';
        while (value >= powers[i])
        {
            value -= powers[i];
            ++digit;
        }
        if (count || digit != '0' || powers[i] == 1u)
        {
            digits[count] = digit;
            ++count;
        }
    }
    cnor_qemu_shell_print_bytes(digits, count);
}

void
cnor_qemu_shell_print_pair(lh_u32_t value)
{
    if (value < 10u)
    {
        cnor_qemu_shell_print("0");
    }
    cnor_qemu_shell_print_number(value);
}
