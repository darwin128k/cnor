/**
 * @file
 * @brief Bind board-owned tables to two roots that contain the kernel image.
 */
#include "targets/qemu/arm/memory/roots.h"
#include "adapters/hardware/arm/paging/layout.h"
#include "cnor/elf32/layout.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Entry alignment of ARM instructions in bytes.
 */
#ifndef CNOR_QEMU_ARM_ENTRY_ALIGNMENT
#    define CNOR_QEMU_ARM_ENTRY_ALIGNMENT 4u
#endif /* CNOR_QEMU_ARM_ENTRY_ALIGNMENT */

lh_bool_t
cnor_qemu_arm_roots_init(cnor_qemu_arm_roots_t *roots, const cnor_qemu_arm_memory_t *layout)
{
    const cnor_qemu_arm_root_t *const storage[] = {&layout->first, &layout->second};
    for (lh_usize_t i = 0; i < CNOR_QEMU_PROGRAM_INSTANCES; ++i)
    {
        if (!cnor_arm_paging_init(&roots->paging[i], &roots->backends[i], storage[i]->directory,
                                  storage[i]->tables, storage[i]->count) ||
            !cnor_virtual_init(&roots->spaces[i], CNOR_ARM_PAGE_SIZE, &roots->backends[i]) ||
            !cnor_qemu_arm_map_kernel(&roots->spaces[i], layout))
        {
            return lh_bool_false;
        }
        cnor_process_image_t image = {&roots->spaces[i], &roots->paging[i],   0,       0,
                                      lh_null,           &roots->contexts[i], lh_null, lh_null};
        roots->native.images[i] = image;
    }
    roots->native.select = cnor_arm_paging_select;
    roots->native.enter = cnor_arm_process_enter;
    roots->native.machine = CNOR_ELF32_MACHINE_ARM;
    roots->native.alignment = CNOR_QEMU_ARM_ENTRY_ALIGNMENT;
    return lh_bool_true;
}

lh_bool_t
cnor_qemu_arm_roots_map_device(cnor_qemu_arm_roots_t *roots, lh_uaddr_t base)
{
    for (lh_usize_t i = 0; i < CNOR_QEMU_PROGRAM_INSTANCES; ++i)
    {
        if (!cnor_virtual_map(&roots->spaces[i], base, base, lh_bool_true))
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}
