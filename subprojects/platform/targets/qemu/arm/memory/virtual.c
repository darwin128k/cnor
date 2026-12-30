/**
 * @file
 * @brief Compose ARM926 paging with the common virtual memory probe.
 */
#include "targets/qemu/arm/memory/virtual.h"
#include "targets/qemu/memory/virtual.h"
#include "targets/qemu/memory/fault.h"
#include "adapters/hardware/arm/exception/exception.h"
#include "targets/qemu/memory/layout.h"
#include "adapters/hardware/arm/paging/paging.h"
#include "adapters/hardware/arm/paging/layout.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_qemu_arm_virtual_test(cnor_physical_t *physical, const cnor_qemu_arm_memory_t *layout)
{
    if (!layout)
    {
        return CNOR_FALSE;
    }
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

    cnor_arm_paging_t native;
    cnor_virtual_backend_t backend;
    cnor_virtual_t space;
    cnor_bool_t ok = cnor_arm_paging_init(&native, &backend, layout->first.directory,
                                          layout->first.tables, layout->first.count) &&
                     cnor_virtual_init(&space, CNOR_ARM_PAGE_SIZE, &backend) &&
                     cnor_qemu_arm_map_kernel(&space, layout) &&
                     cnor_virtual_map(&space, first, first, CNOR_TRUE) &&
                     cnor_virtual_map(&space, second, second, CNOR_TRUE) &&
                     cnor_virtual_map(&space, CNOR_QEMU_VIRTUAL_ALIAS, first, CNOR_TRUE) &&
                     cnor_arm_paging_activate(&native);
    if (ok)
    {
        ok = cnor_qemu_virtual_probe(&space, first, second) &&
             cnor_qemu_fault_probe(&space, first, CNOR_QEMU_VIRTUAL_ALIAS, CNOR_FALSE,
                                   cnor_arm_exception_attach, cnor_arm_exception_detach) &&
             cnor_qemu_fault_probe(&space, first, CNOR_QEMU_FAULT_ALIAS, CNOR_FALSE,
                                   cnor_arm_exception_attach, cnor_arm_exception_detach);
        cnor_arm_paging_deactivate(&native);
        (void)cnor_virtual_unmap(&space, CNOR_QEMU_VIRTUAL_ALIAS);
        ok = cnor_virtual_unmap(&space, first) && cnor_virtual_unmap(&space, second) && ok;
    }
    cnor_bool_t released_first = cnor_physical_release(physical, first);
    cnor_bool_t released_second = cnor_physical_release(physical, second);
    return ok && released_first && released_second;
}
