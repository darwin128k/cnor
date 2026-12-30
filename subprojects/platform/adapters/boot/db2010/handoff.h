/**
 * @file
 * @brief Direct DB2010 prepared-RAM handoff.
 */
#ifndef CNOR_DB2010_HANDOFF_H
#define CNOR_DB2010_HANDOFF_H
#include "adapters/boot/db2010/layout.h"
#include "cnor/boot/info.h"
#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Normalize the declared board RAM and low vector reservation.
 * @param[in] image_end Exclusive end of loaded image, BSS and stacks.
 * @param[out] ranges Writable array with CNOR_DB2010_BOOT_RANGES slots.
 * @param[out] boot Writable normalized boot description.
 * @return true on valid bounds and boot contract.
 *
 * The emulator has already loaded a new CNOR image in external RAM.
 * No firmware, flash contents or boot ROM are needed.
 */
bool
cnor_db2010_handoff(uint64_t image_end, cnor_memory_range_t *ranges, cnor_boot_info_t *boot);
#endif
