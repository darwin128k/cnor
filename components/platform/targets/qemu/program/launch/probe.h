/**
 * @file
 * @brief Shared native proof that a program can run other programs.
 */
#ifndef CNOR_QEMU_PROGRAM_LAUNCH_PROBE_H
#define CNOR_QEMU_PROGRAM_LAUNCH_PROBE_H

#include "cnor/process/pages.h"
#include "cnor/process/image.h"
#include "cnor/process/enter.h"
#include "cnor/memory/space/select.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Start one program from a filesystem and let it run others in the second root.
 * @param[in,out] physical Initialized allocator.
 * @param[in] first Prepared inactive root of the first program.
 * @param[in] second Prepared inactive root of its children, distinct from the first.
 * @param[in] select Native address-space selector.
 * @param[in] enter Native user execution backend.
 * @param[in] machine Expected ELF machine.
 * @param[in] alignment Native entry alignment in bytes.
 * @return true on the expected results, full cleanup and reusable frames.
 */
lh_bool_t
cnor_qemu_program_launch_probe(cnor_physical_t *physical, const cnor_process_image_t *first,
                               const cnor_process_image_t *second, cnor_space_select_fn_t select,
                               cnor_process_enter_fn_t enter, lh_u16_t machine, lh_u32_t alignment);

#endif /* CNOR_QEMU_PROGRAM_LAUNCH_PROBE_H */
