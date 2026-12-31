/**
 * @file
 * @brief Read a user string byte by byte through the checked copy.
 */
#include "cnor/user/memory/string.h"
#include "cnor/user/memory.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_user_memory_string(const cnor_process_pages_t *pages, cnor_user_read_fn_t read, void *context,
                        lh_u32_t address, char *text, lh_usize_t capacity)
{
    if (!text)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < capacity; ++i)
    {
        lh_u8_t byte;
        if (i > LH_U32_T_MAX - address ||
            !cnor_user_memory_read(pages, read, context, address + (lh_u32_t)i, &byte,
                                   sizeof(byte)))
        {
            return lh_bool_false;
        }
        text[i] = (char)byte;
        if (!byte)
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}
