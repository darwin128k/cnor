/**
 * @file
 * @brief Compose independent page-table roots on versatile.
 */
#include "targets/arm/versatile/space.h"
#include "targets/qemu/memory/space.h"
#include "targets/qemu/memory/virtual.h"
#include "adapters/hardware/arm/paging/paging.h"
#include "adapters/hardware/arm/paging/layout.h"

/**
 * @brief Exclusive kernel image end.
 */
extern uint8_t cnor_arm_image_end[];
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
    return cnor_arm_paging_init(&first, &backend_a, cnor_arm_page_directory, cnor_arm_page_tables,
                                count_a) &&
           cnor_arm_paging_init(&second, &backend_b, cnor_arm_process_directory,
                                cnor_arm_process_tables, count_b) &&
           cnor_virtual_init(&a, CNOR_ARM_PAGE_SIZE, &backend_a) &&
           cnor_virtual_init(&b, CNOR_ARM_PAGE_SIZE, &backend_b) &&
           cnor_qemu_map_image(&a, 0, (uintptr_t)cnor_arm_image_end) &&
           cnor_qemu_map_image(&b, 0, (uintptr_t)cnor_arm_image_end) &&
           cnor_qemu_space_probe(physical, &a, &b, &first, &second, cnor_arm_paging_select);
}
