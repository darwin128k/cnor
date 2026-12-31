/**
 * @file
 * @brief Compose independent native ARM926 roots on any prepared board.
 */
#include "targets/qemu/arm/memory/space.h"
#include "targets/qemu/arm/memory/roots.h"
#include "targets/qemu/memory/space.h"
#include "targets/qemu/memory/user.h"
#include "targets/qemu/program/probe.h"
#include "targets/qemu/program/cancel.h"
#if defined(CNOR_QEMU_USE_VFS)
#    include "targets/qemu/program/file/probe.h"
#    include "targets/qemu/program/launch/probe.h"

#endif /* defined(CNOR_QEMU_USE_VFS) */
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief Beginning of the native position-independent user fixture.
 */
extern lh_u8_t cnor_qemu_user_code[];
/**
 * @brief Exclusive end of the user fixture.
 */
extern lh_u8_t cnor_qemu_user_code_end[];

lh_bool_t
cnor_qemu_arm_space_test(cnor_physical_t *physical, const cnor_qemu_arm_memory_t *layout)
{
    if (!layout)
    {
        return lh_bool_false;
    }
    cnor_qemu_arm_roots_t roots;
    cnor_qemu_program_native_t *native = &roots.native;
    cnor_process_image_t *first = &native->images[0];
    cnor_process_image_t *second = &native->images[1];
    return cnor_qemu_arm_roots_init(&roots, layout) &&
           cnor_qemu_space_probe(physical, &roots.spaces[0], &roots.spaces[1], &roots.paging[0],
                                 &roots.paging[1], native->select) &&
           cnor_qemu_arm_roots_map_device(&roots, layout->irq) &&
           cnor_qemu_arm_roots_map_device(&roots, layout->timer) &&
           cnor_qemu_user_probe(
               physical, first, second, native->select, native->enter, cnor_qemu_user_code,
               (lh_uaddr_t)cnor_qemu_user_code_end - (lh_uaddr_t)cnor_qemu_user_code,
               layout->image_start) &&
           cnor_qemu_program_probe(physical, first, second, native->select, native->enter,
                                   native->machine, native->alignment) &&
           cnor_qemu_program_cancel_probe(physical, first, second, native->select, native->enter,
                                          native->machine, native->alignment)
#if defined(CNOR_QEMU_USE_VFS)
           && cnor_qemu_program_file_probe(physical, first, native->select, native->enter,
                                           native->machine, native->alignment) &&
           cnor_qemu_program_launch_probe(physical, native)

#endif /* defined(CNOR_QEMU_USE_VFS) */
        ;
}
