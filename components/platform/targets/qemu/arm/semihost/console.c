/**
 * @file
 * @brief Console writer over semihosting, whose call expects a final zero byte.
 */
#include "targets/qemu/arm/semihost/console.h"
#include "targets/qemu/arm/semihost.h"

/**
 * @brief Bytes passed to the emulator at once.
 */
#ifndef CNOR_ARM_SEMIHOST_CONSOLE_CHUNK_BYTES
#    define CNOR_ARM_SEMIHOST_CONSOLE_CHUNK_BYTES 128u
#endif /* CNOR_ARM_SEMIHOST_CONSOLE_CHUNK_BYTES */

lh_bool_t
cnor_arm_semihost_console_write(void *context, const char *text, lh_usize_t bytes)
{
    char chunk[CNOR_ARM_SEMIHOST_CONSOLE_CHUNK_BYTES + 1u];
    lh_usize_t used = 0;
    (void)context;
    for (lh_usize_t i = 0; i < bytes; ++i)
    {
        chunk[used++] = text[i];
        if (used == CNOR_ARM_SEMIHOST_CONSOLE_CHUNK_BYTES || i + 1u == bytes)
        {
            chunk[used] = '\0';
            cnor_arm_semihost_write(chunk);
            used = 0;
        }
    }
    return lh_bool_true;
}
