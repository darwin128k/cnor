/**
 * @file
 * @brief DB2010 integration of the independent user device service API.
 */
#ifndef CNOR_DB2010_USER_PROBE_H
#define CNOR_DB2010_USER_PROBE_H

#include "cnor/memory/physical.h"
#include "targets/qemu/arm/memory/layout.h"
#include "cnor/types/boolean.h"

/**
 * @brief Run the native unprivileged application through leased LCD and keypad calls.
 * @param[in,out] physical Initialized allocator with free private frames.
 * @param[in] layout Board-native page table and supervisor range binding.
 * @return true for successful application execution and resource teardown.
 */
cnor_bool_t
cnor_db2010_user_service_probe(cnor_physical_t *physical, const cnor_qemu_arm_memory_t *layout);

#endif /* CNOR_DB2010_USER_PROBE_H */
