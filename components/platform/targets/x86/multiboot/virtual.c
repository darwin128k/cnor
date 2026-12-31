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
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Linker-defined inclusive image base.
 */
extern cnor_uint8_t cnor_image_start[];

/**
 * @brief Linker-defined exclusive image end.
 */
extern cnor_uint8_t cnor_image_end[];

/**
 * @brief Target-owned page-aligned directory.
 */
extern cnor_uint32_t cnor_qemu_page_directory[];

/**
 * @brief Target-owned page-aligned page-table pool.
 */
extern cnor_uint32_t cnor_qemu_page_tables[];

/**
 * @brief End of the target-owned page-table pool.
 */
extern cnor_uint32_t cnor_qemu_page_tables_end[];

cnor_bool_t
cnor_qemu_virtual_test(cnor_physical_t *physical)
{
    cnor_uint64_t first;
    cnor_uint64_t second;
    if (!cnor_physical_allocate(physical, &first))
    {
        return CNOR_FALSE;
    }
    if (!cnor_physical_allocate(physical, &second))
    {
        (void)cnor_physical_release(physical, first);
        return CNOR_FALSE;
    }

    cnor_x86_paging_t native;
    cnor_virtual_backend_t backend;
    cnor_virtual_t space;
    cnor_size_t capacity =
        ((cnor_uintptr_t)cnor_qemu_page_tables_end - (cnor_uintptr_t)cnor_qemu_page_tables) /
        CNOR_X86_PAGE_SIZE;
    cnor_bool_t ok = cnor_x86_paging_init(&native, &backend, cnor_qemu_page_directory,
                                          cnor_qemu_page_tables, capacity) &&
                     cnor_virtual_init(&space, CNOR_X86_PAGE_SIZE, &backend) &&
                     cnor_qemu_map_image(&space, (cnor_uintptr_t)cnor_image_start,
                                         (cnor_uintptr_t)cnor_image_end) &&
                     cnor_virtual_map(&space, first, first, CNOR_TRUE) &&
                     cnor_virtual_map(&space, second, second, CNOR_TRUE) &&
                     cnor_virtual_map(&space, CNOR_QEMU_VIRTUAL_ALIAS, first, CNOR_TRUE) &&
                     cnor_x86_paging_activate(&native);
    if (ok)
    {
        ok = cnor_qemu_virtual_probe(&space, first, second) &&
             cnor_qemu_exception_test(&space, first);
        cnor_x86_paging_deactivate(&native);
        (void)cnor_virtual_unmap(&space, CNOR_QEMU_VIRTUAL_ALIAS);
        ok = cnor_virtual_unmap(&space, first) && cnor_virtual_unmap(&space, second) && ok;
    }
    cnor_bool_t released_first = cnor_physical_release(physical, first);
    cnor_bool_t released_second = cnor_physical_release(physical, second);
    return ok && released_first && released_second;
}
