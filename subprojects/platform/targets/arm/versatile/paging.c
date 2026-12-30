/**
 * @file
 * @brief Bind versatile linker symbols and MMIO locations to shared probes.
 */
#include "targets/arm/versatile/paging.h"
#include "adapters/hardware/arm/paging/layout.h"
#include "targets/arm/versatile/layout.h"
/**
 * @brief Inclusive linked image address.
 */
extern uint8_t cnor_arm_image_start[];
/**
 * @brief Exclusive linked image end.
 */
extern uint8_t cnor_arm_image_end[];
/**
 * @brief First native directory.
 */
extern uint32_t cnor_arm_page_directory[];
/**
 * @brief First coarse table pool.
 */
extern uint32_t cnor_arm_page_tables[];
/**
 * @brief Exclusive first table pool end.
 */
extern uint32_t cnor_arm_page_tables_end[];
/**
 * @brief Second native directory.
 */
extern uint32_t cnor_arm_process_directory[];
/**
 * @brief Second coarse table pool.
 */
extern uint32_t cnor_arm_process_tables[];
/**
 * @brief Exclusive second table pool end.
 */
extern uint32_t cnor_arm_process_tables_end[];

void
cnor_versatile_paging_layout(cnor_qemu_arm_memory_t *layout)
{
    layout->image_start = (uintptr_t)cnor_arm_image_start;
    layout->image_end = (uintptr_t)cnor_arm_image_end;
    layout->vector_end = layout->image_start;
    layout->irq = CNOR_VERSATILE_VIC_BASE;
    layout->timer = CNOR_VERSATILE_TIMER_BASE;
    layout->first.directory = cnor_arm_page_directory;
    layout->first.tables = cnor_arm_page_tables;
    layout->first.count = ((uintptr_t)cnor_arm_page_tables_end - (uintptr_t)cnor_arm_page_tables) /
                          CNOR_ARM_TABLE_BYTES;
    layout->second.directory = cnor_arm_process_directory;
    layout->second.tables = cnor_arm_process_tables;
    layout->second.count =
        ((uintptr_t)cnor_arm_process_tables_end - (uintptr_t)cnor_arm_process_tables) /
        CNOR_ARM_TABLE_BYTES;
}
