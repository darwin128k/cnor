/**
 * @file
 * @brief Shared user-mode, syscall and IPC hardware integration probe.
 */
#ifndef CNOR_QEMU_MEMORY_USER_H
#define CNOR_QEMU_MEMORY_USER_H

#include "cnor/memory/physical.h"
#include "cnor/process.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Run two private user images, messages, and deliberate access faults.
 * @param[in,out] physical Initialized allocator.
 * @param[in,out] first Initialized user image with only shared supervisor mappings.
 * @param[in,out] second Other initialized image with shared supervisor mappings.
 * @param[in] select Native address-space transition.
 * @param[in] enter Native user execution entry operation.
 * @param[in] code Borrowed position-independent user test instructions.
 * @param[in] code_size Number of instruction bytes.
 * @param[in] kernel_address Supervisor-only address mapped in both spaces.
 * @return true after user IPC, exit, hardware protection and cleanup succeed.
 *
 * Requires flat addressing and masked IRQs. The images must have distinct
 * native contexts. The code is shared read-only and data pages are private.
 */
cnor_bool_t
cnor_qemu_user_probe(cnor_physical_t *physical, cnor_process_image_t *first,
                     cnor_process_image_t *second, cnor_space_select_fn_t select,
                     cnor_process_enter_fn_t enter, const cnor_uint8_t *code, cnor_size_t code_size,
                     cnor_uintptr_t kernel_address);

#endif /* CNOR_QEMU_MEMORY_USER_H */
