/**
 * @file
 * @brief External Multiboot v1 handoff adapter.
 */
#ifndef CNOR_MULTIBOOT_HANDOFF_H
#define CNOR_MULTIBOOT_HANDOFF_H

#include "cnor/boot/info.h"
#include "adapters/boot/multiboot/storage.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Translate the trusted i386 loader handoff into the portable contract.
 * @param[in] magic Loader-provided magic value.
 * @param[in] information Physical address of the trusted loader information.
 * @param[out] ranges Caller-supplied writable memory range storage.
 * @param[in] capacity Number of range slots.
 * @param[out] boot Writable handoff; valid only on success.
 * @param[out] storage Writable description of consumed raw metadata, valid on success.
 * @return true on successful translation, false if the required map is not valid.
 *
 * The loader's physical pointers are assumed readable in the entered flat address space.
 * The caller owns the normalized range storage and keeps it alive until shutdown.
 * Loader modules are not supported; no unused loader data pointers are retained.
 */
cnor_bool_t
cnor_multiboot_handoff(cnor_uint32_t magic, cnor_uint32_t information, cnor_memory_range_t *ranges,
                       cnor_size_t capacity, cnor_boot_info_t *boot,
                       cnor_multiboot_storage_t *storage);

#endif /* CNOR_MULTIBOOT_HANDOFF_H */
