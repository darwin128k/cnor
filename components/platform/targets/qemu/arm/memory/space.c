/**
 * @file
 * @brief Compose independent native ARM926 roots on any prepared board.
 */
#include "targets/qemu/arm/memory/space.h"
#include "targets/qemu/memory/space.h"
#include "targets/qemu/memory/user.h"
#include "targets/qemu/program/probe.h"
#include "targets/qemu/program/cancel.h"
#if defined(CNOR_QEMU_USE_VFS)
#    include "targets/qemu/program/file/probe.h"

#endif /* defined(CNOR_QEMU_USE_VFS) */
#include "cnor/elf32/layout.h"
#include "adapters/hardware/arm/process/process.h"
#include "targets/qemu/memory/virtual.h"
#include "adapters/hardware/arm/paging/paging.h"
#include "adapters/hardware/arm/paging/layout.h"
#include "cnor/types/numeric.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Beginning of the native position-independent user fixture.
 */
extern cnor_uint8_t cnor_qemu_user_code[];
/**
 * @brief Exclusive end of the user fixture.
 */
extern cnor_uint8_t cnor_qemu_user_code_end[];

cnor_bool_t
cnor_qemu_arm_space_test(cnor_physical_t *physical, const cnor_qemu_arm_memory_t *layout)
{
    if (!layout)
    {
        return CNOR_FALSE;
    }
    cnor_arm_paging_t first, second;
    cnor_virtual_backend_t backend_a, backend_b;
    cnor_virtual_t a, b;
    cnor_bool_t ok =
        cnor_arm_paging_init(&first, &backend_a, layout->first.directory, layout->first.tables,
                             layout->first.count) &&
        cnor_arm_paging_init(&second, &backend_b, layout->second.directory, layout->second.tables,
                             layout->second.count) &&
        cnor_virtual_init(&a, CNOR_ARM_PAGE_SIZE, &backend_a) &&
        cnor_virtual_init(&b, CNOR_ARM_PAGE_SIZE, &backend_b) &&
        cnor_qemu_arm_map_kernel(&a, layout) && cnor_qemu_arm_map_kernel(&b, layout) &&
        cnor_qemu_space_probe(physical, &a, &b, &first, &second, cnor_arm_paging_select) &&
        cnor_virtual_map(&a, layout->irq, layout->irq, CNOR_TRUE) &&
        cnor_virtual_map(&b, layout->irq, layout->irq, CNOR_TRUE) &&
        cnor_virtual_map(&a, layout->timer, layout->timer, CNOR_TRUE) &&
        cnor_virtual_map(&b, layout->timer, layout->timer, CNOR_TRUE);
    cnor_arm_process_context_t context_a, context_b;
    cnor_process_image_t image_a = {&a, &first, 0, 0, CNOR_NULL, &context_a, CNOR_NULL, CNOR_NULL};
    cnor_process_image_t image_b = {&b, &second, 0, 0, CNOR_NULL, &context_b, CNOR_NULL, CNOR_NULL};
    return ok &&
           cnor_qemu_user_probe(physical, &image_a, &image_b, cnor_arm_paging_select,
                                cnor_arm_process_enter, cnor_qemu_user_code,
                                (cnor_uintptr_t)cnor_qemu_user_code_end -
                                    (cnor_uintptr_t)cnor_qemu_user_code,
                                layout->image_start) &&
           cnor_qemu_program_probe(physical, &image_a, &image_b, cnor_arm_paging_select,
                                   cnor_arm_process_enter, CNOR_ELF32_MACHINE_ARM, 4u) &&
           cnor_qemu_program_cancel_probe(physical, &image_a, &image_b, cnor_arm_paging_select,
                                          cnor_arm_process_enter, CNOR_ELF32_MACHINE_ARM, 4u)
#if defined(CNOR_QEMU_USE_VFS)
           && cnor_qemu_program_file_probe(physical, &image_a, cnor_arm_paging_select,
                                           cnor_arm_process_enter, CNOR_ELF32_MACHINE_ARM, 4u)

#endif /* defined(CNOR_QEMU_USE_VFS) */
        ;
}
