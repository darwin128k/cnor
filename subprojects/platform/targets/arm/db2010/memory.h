/**
 * @file
 * @brief Physical RAM probe for the prepared DB2010 model.
 */
#ifndef CNOR_DB2010_TARGET_MEMORY_H
#define CNOR_DB2010_TARGET_MEMORY_H

#include "cnor/boot/info.h"
#include "cnor/memory/physical.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize the full external RAM allocator and verify physical reads and writes.
 * @param[in] boot Normalized board-owned boot description.
 * @param[out] physical Writable allocator using board-owned static storage.
 * @return true after distinct page writes, release and reuse.
 */
cnor_bool_t
cnor_db2010_memory_test(const cnor_boot_info_t *boot, cnor_physical_t *physical);

#endif /* CNOR_DB2010_TARGET_MEMORY_H */
