/**
 * @file
 * @brief Map common ARM supervisor ranges without assuming contiguous RAM.
 */
#include "targets/qemu/arm/memory/layout.h"
#include "targets/qemu/memory/virtual.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_qemu_arm_map_kernel(cnor_virtual_t *space, const cnor_qemu_arm_memory_t *layout)
{
    return layout && layout->vector_end && layout->vector_end <= layout->image_start &&
           cnor_qemu_map_image(space, 0, layout->vector_end) &&
           cnor_qemu_map_image(space, layout->image_start, layout->image_end);
}
