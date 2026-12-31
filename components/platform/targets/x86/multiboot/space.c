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
#    include "targets/qemu/program/launch/probe.h"

#endif /* defined(CNOR_QEMU_USE_VFS) */
#include "cnor/elf32/layout.h"
#include "adapters/hardware/x86/process/process.h"
#include "targets/qemu/memory/virtual.h"
#include "adapters/hardware/x86/paging/paging.h"
#include "adapters/hardware/x86/paging/layout.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Inclusive kernel image base.
 */
extern lh_u8_t cnor_image_start[];
/**
 * @brief Exclusive kernel image end.
 */
extern lh_u8_t cnor_image_end[];
/**
 * @brief Aligned directory.
 */
extern lh_u32_t cnor_qemu_page_directory[];
/**
 * @brief Aligned coarse table pool.
 */
extern lh_u32_t cnor_qemu_page_tables[];
/**
 * @brief Exclusive table pool end.
 */
extern lh_u32_t cnor_qemu_page_tables_end[];
/**
 * @brief Aligned directory.
 */
extern lh_u32_t cnor_qemu_process_directory[];
/**
 * @brief Aligned coarse table pool.
 */
extern lh_u32_t cnor_qemu_process_tables[];
/**
 * @brief Exclusive table pool end.
 */
extern lh_u32_t cnor_qemu_process_tables_end[];

/**
 * @brief Beginning of the native position-independent user fixture.
 */
extern lh_u8_t cnor_qemu_user_code[];
/**
 * @brief Exclusive end of the user fixture.
 */
extern lh_u8_t cnor_qemu_user_code_end[];

lh_bool_t
cnor_qemu_space_test(cnor_physical_t *physical)
{
    cnor_x86_paging_t first, second;
    cnor_virtual_backend_t backend_a, backend_b;
    cnor_virtual_t a, b;
    lh_usize_t count_a =
        ((lh_uaddr_t)cnor_qemu_page_tables_end - (lh_uaddr_t)cnor_qemu_page_tables) /
        CNOR_X86_PAGE_SIZE;
    lh_usize_t count_b =
        ((lh_uaddr_t)cnor_qemu_process_tables_end - (lh_uaddr_t)cnor_qemu_process_tables) /
        CNOR_X86_PAGE_SIZE;
    lh_bool_t ok =
        cnor_x86_paging_init(&first, &backend_a, cnor_qemu_page_directory, cnor_qemu_page_tables,
                             count_a) &&
        cnor_x86_paging_init(&second, &backend_b, cnor_qemu_process_directory,
                             cnor_qemu_process_tables, count_b) &&
        cnor_virtual_init(&a, CNOR_X86_PAGE_SIZE, &backend_a) &&
        cnor_virtual_init(&b, CNOR_X86_PAGE_SIZE, &backend_b) &&
        cnor_qemu_map_image(&a, (lh_uaddr_t)cnor_image_start, (lh_uaddr_t)cnor_image_end) &&
        cnor_qemu_map_image(&b, (lh_uaddr_t)cnor_image_start, (lh_uaddr_t)cnor_image_end) &&
        cnor_qemu_space_probe(physical, &a, &b, &first, &second, cnor_x86_paging_select);
    cnor_x86_process_context_t context_a, context_b;
    cnor_process_image_t image_a = {&a, &first, 0, 0, lh_null, &context_a, lh_null, lh_null};
    cnor_process_image_t image_b = {&b, &second, 0, 0, lh_null, &context_b, lh_null, lh_null};
    return ok &&
           cnor_qemu_user_probe(physical, &image_a, &image_b, cnor_x86_paging_select,
                                cnor_x86_process_enter, cnor_qemu_user_code,
                                (lh_uaddr_t)cnor_qemu_user_code_end -
                                    (lh_uaddr_t)cnor_qemu_user_code,
                                (lh_uaddr_t)cnor_image_start) &&
           cnor_qemu_program_probe(physical, &image_a, &image_b, cnor_x86_paging_select,
                                   cnor_x86_process_enter, CNOR_ELF32_MACHINE_X86, 1u) &&
           cnor_qemu_program_cancel_probe(physical, &image_a, &image_b, cnor_x86_paging_select,
                                          cnor_x86_process_enter, CNOR_ELF32_MACHINE_X86, 1u)
#if defined(CNOR_QEMU_USE_VFS)
           && cnor_qemu_program_file_probe(physical, &image_a, cnor_x86_paging_select,
                                           cnor_x86_process_enter, CNOR_ELF32_MACHINE_X86, 1u) &&
           cnor_qemu_program_launch_probe(physical, &image_a, &image_b, cnor_x86_paging_select,
                                          cnor_x86_process_enter, CNOR_ELF32_MACHINE_X86, 1u)

#endif /* defined(CNOR_QEMU_USE_VFS) */
        ;
}
