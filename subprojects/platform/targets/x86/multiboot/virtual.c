/**
 * @file
 * @brief Compose the portable virtual contract with actual legacy x86 paging.
 */
#include "targets/x86/multiboot/virtual.h"
#include "targets/qemu/memory/virtual.h"
#include "targets/x86/multiboot/exception.h"
#include "targets/x86/multiboot/layout.h"
#include "cnor/memory/virtual.h"
#include "adapters/hardware/x86/paging/paging.h"
#include "adapters/hardware/x86/paging/layout.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Linker-defined inclusive image base.
 */
extern uint8_t cnor_image_start[];

/**
 * @brief Linker-defined exclusive image end.
 */
extern uint8_t cnor_image_end[];

/**
 * @brief Target-owned page-aligned directory.
 */
extern uint32_t cnor_qemu_page_directory[];

/**
 * @brief Target-owned page-aligned page-table pool.
 */
extern uint32_t cnor_qemu_page_tables[];

/**
 * @brief End of the target-owned page-table pool.
 */
extern uint32_t cnor_qemu_page_tables_end[];

bool
cnor_qemu_virtual_test(cnor_physical_t *physical)
{
    uint64_t first;
    uint64_t second;
    if (!cnor_physical_allocate(physical, &first))
    {
        return false;
    }
    if (!cnor_physical_allocate(physical, &second))
    {
        (void)cnor_physical_release(physical, first);
        return false;
    }

    cnor_x86_paging_t native;
    cnor_virtual_backend_t backend;
    cnor_virtual_t space;
    size_t capacity = ((uintptr_t)cnor_qemu_page_tables_end - (uintptr_t)cnor_qemu_page_tables) /
                      CNOR_X86_PAGE_SIZE;
    bool ok = cnor_x86_paging_init(&native, &backend, cnor_qemu_page_directory,
                                   cnor_qemu_page_tables, capacity) &&
              cnor_virtual_init(&space, CNOR_X86_PAGE_SIZE, &backend) &&
              cnor_qemu_map_image(&space, (uintptr_t)cnor_image_start, (uintptr_t)cnor_image_end) &&
              cnor_virtual_map(&space, first, first, true) &&
              cnor_virtual_map(&space, second, second, true) &&
              cnor_virtual_map(&space, CNOR_QEMU_VIRTUAL_ALIAS, first, true) &&
              cnor_x86_paging_activate(&native);
    if (ok)
    {
        ok = cnor_qemu_virtual_probe(&space, first, second) &&
             cnor_qemu_exception_test(&space, first);
        cnor_x86_paging_deactivate(&native);
        (void)cnor_virtual_unmap(&space, CNOR_QEMU_VIRTUAL_ALIAS);
        ok = cnor_virtual_unmap(&space, first) && cnor_virtual_unmap(&space, second) && ok;
    }
    bool released_first = cnor_physical_release(physical, first);
    bool released_second = cnor_physical_release(physical, second);
    return ok && released_first && released_second;
}
