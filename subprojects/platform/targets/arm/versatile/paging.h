/**
 * @file
 * @brief versatile board binding for shared ARM926 memory probes.
 */
#ifndef CNOR_VERSATILE_TARGET_PAGING_H
#define CNOR_VERSATILE_TARGET_PAGING_H

#include "targets/qemu/arm/memory/layout.h"

/**
 * @brief Bind native page-table storage and identity regions.
 * @param[out] layout Writable board layout.
 */
void
cnor_versatile_paging_layout(cnor_qemu_arm_memory_t *layout);

#endif /* CNOR_VERSATILE_TARGET_PAGING_H */
