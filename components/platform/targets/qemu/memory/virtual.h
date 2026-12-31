/**
 * @file
 * @brief Hardware-independent alias and translation probe.
 */
#ifndef CNOR_QEMU_MEMORY_VIRTUAL_H
#define CNOR_QEMU_MEMORY_VIRTUAL_H

#include "cnor/memory/virtual.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Verify translations and hardware alias reads and writes while paging is active.
 * @param[in,out] space Active space with the shared alias initially mapped to first.
 * @param[in] first Identity-mapped first frame.
 * @param[in] second Identity-mapped second frame.
 * @return true after alias, unmap, read-only rebind and writable rebind checks.
 */
cnor_bool_t
cnor_qemu_virtual_probe(cnor_virtual_t *space, cnor_uint64_t first, cnor_uint64_t second);
/**
 * @brief Identity-map a supervisor-only range containing the live kernel.
 * @param[in,out] space Initialized virtual space.
 * @param[in] start Inclusive physical address.
 * @param[in] end Exclusive physical address.
 * @return true on success, false if invalid or a page could not be installed.
 */
cnor_bool_t
cnor_qemu_map_image(cnor_virtual_t *space, cnor_uint64_t start, cnor_uint64_t end);

#endif /* CNOR_QEMU_MEMORY_VIRTUAL_H */
