/**
 * @file
 * @brief Compose independent page-table roots on versatile.
 */
#include "targets/arm/versatile/space.h"
#include "targets/arm/versatile/layout.h"
#include "targets/qemu/memory/space.h"
#include "targets/qemu/memory/user.h"
#include "adapters/hardware/arm/process/process.h"
#include "targets/qemu/memory/virtual.h"
#include "adapters/hardware/arm/paging/paging.h"
#include "adapters/hardware/arm/paging/layout.h"

/**
 * @brief Exclusive kernel image end.
 */
extern uint8_t cnor_arm_image_end[];
/**
 * @brief Inclusive kernel image base.
 */
extern uint8_t cnor_arm_image_start[];
/**
 * @brief Aligned directory.
 */
extern uint32_t cnor_arm_page_directory[];
/**
 * @brief Aligned coarse table pool.
 */
extern uint32_t cnor_arm_page_tables[];
/**
 * @brief Exclusive table pool end.
 */
extern uint32_t cnor_arm_page_tables_end[];
/**
 * @brief Aligned directory.
 */
extern uint32_t cnor_arm_process_directory[];
/**
 * @brief Aligned coarse table pool.
 */
extern uint32_t cnor_arm_process_tables[];
/**
 * @brief Exclusive table pool end.
 */
extern uint32_t cnor_arm_process_tables_end[];

/**
 * @brief Beginning of the native position-independent user fixture.
 */
extern uint8_t cnor_qemu_user_code[];
/**
 * @brief Exclusive end of the user fixture.
 */
extern uint8_t cnor_qemu_user_code_end[];

bool
cnor_versatile_space_test(cnor_physical_t *physical)
{
    cnor_arm_paging_t first, second;
    cnor_virtual_backend_t backend_a, backend_b;
    cnor_virtual_t a, b;
    size_t count_a = ((uintptr_t)cnor_arm_page_tables_end - (uintptr_t)cnor_arm_page_tables) /
                     CNOR_ARM_TABLE_BYTES;
    size_t count_b = ((uintptr_t)cnor_arm_process_tables_end - (uintptr_t)cnor_arm_process_tables) /
                     CNOR_ARM_TABLE_BYTES;
    bool ok = cnor_arm_paging_init(&first, &backend_a, cnor_arm_page_directory,
                                   cnor_arm_page_tables, count_a) &&
              cnor_arm_paging_init(&second, &backend_b, cnor_arm_process_directory,
                                   cnor_arm_process_tables, count_b) &&
              cnor_virtual_init(&a, CNOR_ARM_PAGE_SIZE, &backend_a) &&
              cnor_virtual_init(&b, CNOR_ARM_PAGE_SIZE, &backend_b) &&
              cnor_qemu_map_image(&a, 0, (uintptr_t)cnor_arm_image_end) &&
              cnor_qemu_map_image(&b, 0, (uintptr_t)cnor_arm_image_end) &&
              cnor_qemu_space_probe(physical, &a, &b, &first, &second, cnor_arm_paging_select) &&
              cnor_virtual_map(&a, CNOR_VERSATILE_VIC_BASE, CNOR_VERSATILE_VIC_BASE, true) &&
              cnor_virtual_map(&b, CNOR_VERSATILE_VIC_BASE, CNOR_VERSATILE_VIC_BASE, true) &&
              cnor_virtual_map(&a, CNOR_VERSATILE_TIMER_BASE, CNOR_VERSATILE_TIMER_BASE, true) &&
              cnor_virtual_map(&b, CNOR_VERSATILE_TIMER_BASE, CNOR_VERSATILE_TIMER_BASE, true);
    cnor_arm_process_context_t context_a, context_b;
    cnor_process_image_t image_a = {&a, &first, 0, 0, NULL, &context_a, NULL, NULL};
    cnor_process_image_t image_b = {&b, &second, 0, 0, NULL, &context_b, NULL, NULL};
    return ok &&
           cnor_qemu_user_probe(physical, &image_a, &image_b, cnor_arm_paging_select,
                                cnor_arm_process_enter, cnor_qemu_user_code,
                                (uintptr_t)cnor_qemu_user_code_end - (uintptr_t)cnor_qemu_user_code,
                                (uintptr_t)cnor_arm_image_start);
}
