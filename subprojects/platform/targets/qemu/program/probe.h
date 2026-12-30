/**
 * @file
 * @brief Shared end-to-end ELF32 and private resource reclamation probe.
 */
#ifndef CNOR_QEMU_PROGRAM_PROBE_H
#define CNOR_QEMU_PROGRAM_PROBE_H

#include "cnor/process.h"
#include "cnor/memory/physical.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Load the separately linked executable twice and schedule both private processes.
 * @param[in,out] physical Initialized flat physical page allocator.
 * @param[in] first Borrowed prepared first native root and continuation.
 * @param[in] second Borrowed distinct second native root and continuation.
 * @param[in] select Native address-space transition.
 * @param[in] enter Native user execution operation.
 * @param[in] machine Required ELF machine identifier.
 * @param[in] alignment Native entry alignment in bytes.
 * @return true after both processes have terminated and every private frame is reused.
 *
 * Requires masked IRQs, flat addressing and an active hardware timer.
 * Native root storage belongs to the board and is returned to its caller.
 */
cnor_bool_t
cnor_qemu_program_probe(cnor_physical_t *physical, const cnor_process_image_t *first,
                        const cnor_process_image_t *second, cnor_space_select_fn_t select,
                        cnor_process_enter_fn_t enter, cnor_uint16_t machine,
                        cnor_uint32_t alignment);

#endif /* CNOR_QEMU_PROGRAM_PROBE_H */
