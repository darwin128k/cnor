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
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/address/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Linker-defined inclusive image base.
 */
extern lh_uint8_t cnor_image_start[];

/**
 * @brief Linker-defined exclusive image end.
 */
extern lh_uint8_t cnor_image_end[];

/**
 * @brief Target-owned page-aligned directory.
 */
extern lh_uint32_t cnor_qemu_page_directory[];

/**
 * @brief Target-owned page-aligned page-table pool.
 */
extern lh_uint32_t cnor_qemu_page_tables[];

/**
 * @brief End of the target-owned page-table pool.
 */
extern lh_uint32_t cnor_qemu_page_tables_end[];

lh_bool_t
cnor_qemu_virtual_test(cnor_physical_t *physical)
{
    lh_uint64_t first;
    lh_uint64_t second;
    if (!cnor_physical_allocate(physical, &first))
    {
        return LH_FALSE;
    }
    if (!cnor_physical_allocate(physical, &second))
    {
        (void)cnor_physical_release(physical, first);
        return LH_FALSE;
    }

    cnor_x86_paging_t native;
    cnor_virtual_backend_t backend;
    cnor_virtual_t space;
    lh_size_t capacity =
        ((lh_uintptr_t)cnor_qemu_page_tables_end - (lh_uintptr_t)cnor_qemu_page_tables) /
        CNOR_X86_PAGE_SIZE;
    lh_bool_t ok =
        cnor_x86_paging_init(&native, &backend, cnor_qemu_page_directory, cnor_qemu_page_tables,
                             capacity) &&
        cnor_virtual_init(&space, CNOR_X86_PAGE_SIZE, &backend) &&
        cnor_qemu_map_image(&space, (lh_uintptr_t)cnor_image_start, (lh_uintptr_t)cnor_image_end) &&
        cnor_virtual_map(&space, first, first, LH_TRUE) &&
        cnor_virtual_map(&space, second, second, LH_TRUE) &&
        cnor_virtual_map(&space, CNOR_QEMU_VIRTUAL_ALIAS, first, LH_TRUE) &&
        cnor_x86_paging_activate(&native);
    if (ok)
    {
        ok = cnor_qemu_virtual_probe(&space, first, second) &&
             cnor_qemu_exception_test(&space, first);
        cnor_x86_paging_deactivate(&native);
        (void)cnor_virtual_unmap(&space, CNOR_QEMU_VIRTUAL_ALIAS);
        ok = cnor_virtual_unmap(&space, first) && cnor_virtual_unmap(&space, second) && ok;
    }
    lh_bool_t released_first = cnor_physical_release(physical, first);
    lh_bool_t released_second = cnor_physical_release(physical, second);
    return ok && released_first && released_second;
}
