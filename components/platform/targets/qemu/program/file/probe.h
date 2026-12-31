/**
 * @file
 * @brief Shared native proof of user file syscalls on prepared address spaces.
 */
#ifndef CNOR_QEMU_PROGRAM_FILE_PROBE_H
#define CNOR_QEMU_PROGRAM_FILE_PROBE_H

#include "cnor/process/pages.h"
#include "cnor/process/image.h"
#include "cnor/process/enter.h"
#include "cnor/memory/space/select.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Load and execute the real file fixture using trusted native root operations.
 * @param[in,out] physical Initialized allocator.
 * @param[in] native Prepared inactive root.
 * @param[in] select Native address-space selector.
 * @param[in] enter Native user execution backend.
 * @param[in] machine Expected ELF machine.
 * @param[in] alignment Native entry alignment in bytes.
 * @return true on verified user calls, stored payload and terminal cleanup.
 */
cnor_bool_t
cnor_qemu_program_file_probe(cnor_physical_t *physical, const cnor_process_image_t *native,
                             cnor_space_select_fn_t select, cnor_process_enter_fn_t enter,
                             cnor_uint16_t machine, cnor_uint32_t alignment);

#endif /* CNOR_QEMU_PROGRAM_FILE_PROBE_H */
