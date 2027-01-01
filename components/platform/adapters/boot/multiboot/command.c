/**
 * @file
 * @brief Command line in the Multiboot v1 information.
 */
#include "adapters/boot/multiboot/command.h"
#include "adapters/boot/multiboot/layout.h"
#include "adapters/boot/multiboot/memory.h"

lh_u32_t
cnor_multiboot_command(const lh_u8_t *information)
{
    lh_u32_t flags = cnor_multiboot_read_u32(information + CNOR_MULTIBOOT_FLAGS_OFFSET);
    return flags & CNOR_MULTIBOOT_COMMAND_FLAG
               ? cnor_multiboot_read_u32(information + CNOR_MULTIBOOT_COMMAND_OFFSET)
               : 0u;
}
