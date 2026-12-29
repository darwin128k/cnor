/**
 * @file
 * @brief Compose ARM926 paging with the common virtual memory probe.
 */
#include "targets/arm/versatile/virtual.h"
#include "targets/qemu/memory/virtual.h"
#include "targets/qemu/memory/fault.h"
#include "adapters/hardware/arm/exception/exception.h"
#include "targets/qemu/memory/layout.h"
#include "adapters/hardware/arm/paging/paging.h"
#include "adapters/hardware/arm/paging/layout.h"

/**
 * @brief Exclusive end of the image, including vectors' backing memory and tables.
 */
extern uint8_t cnor_arm_image_end[];
/**
 * @brief Aligned first-level directory.
 */
extern uint32_t cnor_arm_page_directory[];
/**
 * @brief Aligned coarse-table pool.
 */
extern uint32_t cnor_arm_page_tables[];
/**
 * @brief Exclusive end of the coarse-table pool.
 */
extern uint32_t cnor_arm_page_tables_end[];

/**
 * @brief Map low vectors, the linked image and both allocated frames.
 * @param[in,out] space Initialized virtual space.
 * @param[in] first First physical frame.
 * @param[in] second Second physical frame.
 * @return true after mapping the complete live execution environment.
 */
static bool
map_image(cnor_virtual_t *space, uint64_t first, uint64_t second)
{
    for (uint64_t address = 0; address < (uintptr_t)cnor_arm_image_end;
         address += CNOR_ARM_PAGE_SIZE)
    {
        if (!cnor_virtual_map(space, address, address, true))
        {
            return false;
        }
    }
    return cnor_virtual_map(space, first, first, true) &&
           cnor_virtual_map(space, second, second, true);
}

bool
cnor_versatile_virtual_test(cnor_physical_t *physical)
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

    cnor_arm_paging_t native;
    cnor_virtual_backend_t backend;
    cnor_virtual_t space;
    size_t capacity = ((uintptr_t)cnor_arm_page_tables_end - (uintptr_t)cnor_arm_page_tables) /
                      CNOR_ARM_TABLE_BYTES;
    bool ok = cnor_arm_paging_init(&native, &backend, cnor_arm_page_directory, cnor_arm_page_tables,
                                   capacity) &&
              cnor_virtual_init(&space, CNOR_ARM_PAGE_SIZE, &backend) &&
              map_image(&space, first, second) &&
              cnor_virtual_map(&space, CNOR_QEMU_VIRTUAL_ALIAS, first, true) &&
              cnor_arm_paging_activate(&native);
    if (ok)
    {
        ok = cnor_qemu_virtual_probe(&space, first, second) &&
             cnor_qemu_fault_probe(&space, first, CNOR_QEMU_VIRTUAL_ALIAS, false,
                                   cnor_arm_exception_attach, cnor_arm_exception_detach) &&
             cnor_qemu_fault_probe(&space, first, CNOR_QEMU_FAULT_ALIAS, false,
                                   cnor_arm_exception_attach, cnor_arm_exception_detach);
        cnor_arm_paging_deactivate(&native);
        (void)cnor_virtual_unmap(&space, CNOR_QEMU_VIRTUAL_ALIAS);
        ok = cnor_virtual_unmap(&space, first) && cnor_virtual_unmap(&space, second) && ok;
    }
    bool released_first = cnor_physical_release(physical, first);
    bool released_second = cnor_physical_release(physical, second);
    return ok && released_first && released_second;
}
