/**
 * @file
 * @brief Shared actual user-mode cancellation probe.
 */
#ifndef CNOR_QEMU_PROGRAM_CANCEL_H
#define CNOR_QEMU_PROGRAM_CANCEL_H

#include "cnor/process.h"
#include "cnor/memory/physical.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Cancel two loaded processes blocked on different notification producers.
 * @param[in,out] physical Initialized flat physical page allocator.
 * @param[in] first Borrowed first native root and continuation.
 * @param[in] second Borrowed distinct second native root and continuation.
 * @param[in] select Native address-space transition.
 * @param[in] enter Native user execution operation.
 * @param[in] machine Required target ELF machine identifier.
 * @param[in] alignment Native entry alignment in bytes.
 * @return true after cancellation, late notification rejection and resource reuse.
 */
cnor_bool_t
cnor_qemu_program_cancel_probe(cnor_physical_t *physical, const cnor_process_image_t *first,
                               const cnor_process_image_t *second, cnor_space_select_fn_t select,
                               cnor_process_enter_fn_t enter, cnor_uint16_t machine,
                               cnor_uint32_t alignment);

#endif /* CNOR_QEMU_PROGRAM_CANCEL_H */
