/**
 * @file
 * @brief Compose independent page-table roots on multiboot.
 */
#include "targets/x86/multiboot/space.h"
#include "targets/qemu/memory/space.h"
#include "targets/qemu/memory/user.h"
#include "targets/qemu/program/probe.h"
#include "targets/qemu/program/cancel.h"
#if defined(CNOR_QEMU_USE_VFS)
#    include "targets/qemu/program/file/probe.h"
#endif
#include "cnor/elf32/layout.h"
#include "adapters/hardware/x86/process/process.h"
#include "targets/qemu/memory/virtual.h"
#include "adapters/hardware/x86/paging/paging.h"
#include "adapters/hardware/x86/paging/layout.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Inclusive kernel image base.
 */
extern uint8_t cnor_image_start[];
/**
 * @brief Exclusive kernel image end.
 */
extern uint8_t cnor_image_end[];
/**
 * @brief Aligned directory.
 */
extern uint32_t cnor_qemu_page_directory[];
/**
 * @brief Aligned coarse table pool.
 */
extern uint32_t cnor_qemu_page_tables[];
/**
 * @brief Exclusive table pool end.
 */
extern uint32_t cnor_qemu_page_tables_end[];
/**
 * @brief Aligned directory.
 */
extern uint32_t cnor_qemu_process_directory[];
/**
 * @brief Aligned coarse table pool.
 */
extern uint32_t cnor_qemu_process_tables[];
/**
 * @brief Exclusive table pool end.
 */
extern uint32_t cnor_qemu_process_tables_end[];

/**
 * @brief Beginning of the native position-independent user fixture.
 */
extern uint8_t cnor_qemu_user_code[];
/**
 * @brief Exclusive end of the user fixture.
 */
extern uint8_t cnor_qemu_user_code_end[];

bool
cnor_qemu_space_test(cnor_physical_t *physical)
{
    cnor_x86_paging_t first, second;
    cnor_virtual_backend_t backend_a, backend_b;
    cnor_virtual_t a, b;
    size_t count_a = ((uintptr_t)cnor_qemu_page_tables_end - (uintptr_t)cnor_qemu_page_tables) /
                     CNOR_X86_PAGE_SIZE;
    size_t count_b =
        ((uintptr_t)cnor_qemu_process_tables_end - (uintptr_t)cnor_qemu_process_tables) /
        CNOR_X86_PAGE_SIZE;
    bool ok = cnor_x86_paging_init(&first, &backend_a, cnor_qemu_page_directory,
                                   cnor_qemu_page_tables, count_a) &&
              cnor_x86_paging_init(&second, &backend_b, cnor_qemu_process_directory,
                                   cnor_qemu_process_tables, count_b) &&
              cnor_virtual_init(&a, CNOR_X86_PAGE_SIZE, &backend_a) &&
              cnor_virtual_init(&b, CNOR_X86_PAGE_SIZE, &backend_b) &&
              cnor_qemu_map_image(&a, (uintptr_t)cnor_image_start, (uintptr_t)cnor_image_end) &&
              cnor_qemu_map_image(&b, (uintptr_t)cnor_image_start, (uintptr_t)cnor_image_end) &&
              cnor_qemu_space_probe(physical, &a, &b, &first, &second, cnor_x86_paging_select);
    cnor_x86_process_context_t context_a, context_b;
    cnor_process_image_t image_a = {&a, &first, 0, 0, NULL, &context_a, NULL, NULL};
    cnor_process_image_t image_b = {&b, &second, 0, 0, NULL, &context_b, NULL, NULL};
    return ok &&
           cnor_qemu_user_probe(physical, &image_a, &image_b, cnor_x86_paging_select,
                                cnor_x86_process_enter, cnor_qemu_user_code,
                                (uintptr_t)cnor_qemu_user_code_end - (uintptr_t)cnor_qemu_user_code,
                                (uintptr_t)cnor_image_start) &&
           cnor_qemu_program_probe(physical, &image_a, &image_b, cnor_x86_paging_select,
                                   cnor_x86_process_enter, CNOR_ELF32_MACHINE_X86, 1u) &&
           cnor_qemu_program_cancel_probe(physical, &image_a, &image_b, cnor_x86_paging_select,
                                          cnor_x86_process_enter, CNOR_ELF32_MACHINE_X86, 1u)
#if defined(CNOR_QEMU_USE_VFS)
           && cnor_qemu_program_file_probe(physical, &image_a, cnor_x86_paging_select,
                                           cnor_x86_process_enter, CNOR_ELF32_MACHINE_X86, 1u)
#endif
        ;
}
