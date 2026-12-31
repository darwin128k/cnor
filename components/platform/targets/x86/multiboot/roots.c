/**
 * @file
 * @brief Bind the linked tables to two roots that contain the kernel image.
 */
#include "targets/x86/multiboot/roots.h"
#include "targets/qemu/memory/virtual.h"
#include "adapters/hardware/x86/paging/layout.h"
#include "cnor/elf32/layout.h"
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

lh_bool_t
cnor_qemu_x86_roots_init(cnor_qemu_x86_roots_t *roots)
{
    lh_u32_t *const directories[] = {cnor_qemu_page_directory, cnor_qemu_process_directory};
    lh_u32_t *const tables[] = {cnor_qemu_page_tables, cnor_qemu_process_tables};
    lh_u32_t *const ends[] = {cnor_qemu_page_tables_end, cnor_qemu_process_tables_end};
    for (lh_usize_t i = 0; i < CNOR_QEMU_PROGRAM_INSTANCES; ++i)
    {
        lh_usize_t count = ((lh_uaddr_t)ends[i] - (lh_uaddr_t)tables[i]) / CNOR_X86_PAGE_SIZE;
        if (!cnor_x86_paging_init(&roots->paging[i], &roots->backends[i], directories[i], tables[i],
                                  count) ||
            !cnor_virtual_init(&roots->spaces[i], CNOR_X86_PAGE_SIZE, &roots->backends[i]) ||
            !cnor_qemu_map_image(&roots->spaces[i], (lh_uaddr_t)cnor_image_start,
                                 (lh_uaddr_t)cnor_image_end))
        {
            return lh_bool_false;
        }
        cnor_process_image_t image = {&roots->spaces[i], &roots->paging[i],   0,       0,
                                      lh_null,           &roots->contexts[i], lh_null, lh_null};
        roots->native.images[i] = image;
    }
    roots->native.select = cnor_x86_paging_select;
    roots->native.enter = cnor_x86_process_enter;
    roots->native.machine = CNOR_ELF32_MACHINE_X86;
    roots->native.alignment = 1u;
    return lh_bool_true;
}
