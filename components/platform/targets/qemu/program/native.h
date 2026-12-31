/**
 * @file
 * @brief Board operations and page roots that run user programs.
 */
#ifndef CNOR_QEMU_PROGRAM_NATIVE_H
#define CNOR_QEMU_PROGRAM_NATIVE_H

#include "targets/qemu/program/layout.h"
#include "cnor/process/image.h"
#include "cnor/process/enter.h"
#include "cnor/memory/space/select.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Everything that a common composition needs to execute programs on a board.
 */
struct cnor_qemu_program_native
{
    /**
     * @brief Prepared inactive images over distinct roots, without a program.
     */
    cnor_process_image_t images[CNOR_QEMU_PROGRAM_INSTANCES];
    /**
     * @brief Native address-space selector.
     */
    cnor_space_select_fn_t select;
    /**
     * @brief Native user execution backend.
     */
    cnor_process_enter_fn_t enter;
    /**
     * @brief Expected ELF machine.
     */
    lh_u16_t machine;
    /**
     * @brief Native entry alignment in bytes.
     */
    lh_u32_t alignment;
};
/**
 * @brief Alias for the native side of program execution.
 */
typedef struct cnor_qemu_program_native cnor_qemu_program_native_t;

#endif /* CNOR_QEMU_PROGRAM_NATIVE_H */
