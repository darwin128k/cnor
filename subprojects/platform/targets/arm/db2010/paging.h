/**
 * @file
 * @brief db2010 board binding for shared ARM926 memory probes.
 */
#ifndef CNOR_DB2010_TARGET_PAGING_H
#define CNOR_DB2010_TARGET_PAGING_H

#include "targets/qemu/arm/memory/layout.h"

/**
 * @brief Bind native page-table storage and identity regions.
 * @param[out] layout Writable board layout.
 */
void
cnor_db2010_paging_layout(cnor_qemu_arm_memory_t *layout);

#endif /* CNOR_DB2010_TARGET_PAGING_H */
