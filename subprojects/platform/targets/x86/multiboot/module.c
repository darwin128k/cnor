/**
 * @file
 * @brief Compose an isolated x86 identity space for protected module execution.
 */
#include "targets/x86/multiboot/module.h"
#include "targets/qemu/module/ram.h"
#include "targets/qemu/memory/virtual.h"
#include "adapters/hardware/x86/paging/paging.h"
#include "adapters/hardware/x86/paging/layout.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Inclusive linked kernel image address.
 */
extern uint8_t cnor_image_start[];
/**
 * @brief Exclusive linked kernel image address.
 */
extern uint8_t cnor_image_end[];
/**
 * @brief Exclusive native directory.
 */
extern uint32_t cnor_qemu_page_directory[];
/**
 * @brief Bounded native page table storage.
 */
extern uint32_t cnor_qemu_page_tables[];
/**
 * @brief Exclusive table storage end.
 */
extern uint32_t cnor_qemu_page_tables_end[];

bool
cnor_qemu_x86_module_probe(const cnor_boot_info_t *boot)
{
    cnor_x86_paging_t native;
    cnor_virtual_backend_t backend;
    cnor_virtual_t space;
    size_t capacity = ((uintptr_t)cnor_qemu_page_tables_end - (uintptr_t)cnor_qemu_page_tables) /
                      CNOR_X86_PAGE_SIZE;
    if (!cnor_x86_paging_init(&native, &backend, cnor_qemu_page_directory, cnor_qemu_page_tables,
                              capacity) ||
        !cnor_virtual_init(&space, CNOR_X86_PAGE_SIZE, &backend) ||
        !cnor_qemu_map_image(&space, (uintptr_t)cnor_image_start, (uintptr_t)cnor_image_end) ||
        !cnor_x86_paging_activate(&native))
    {
        return false;
    }
    bool ok = cnor_qemu_module_ram_probe(boot, &space);
    cnor_x86_paging_deactivate(&native);
    return ok;
}
