/**
 * @file
 * @brief Bind db2010 linker symbols and MMIO locations to shared probes.
 */
#include "targets/arm/db2010/paging.h"
#include "adapters/hardware/arm/paging/layout.h"
#include "adapters/boot/db2010/layout.h"
#include "adapters/hardware/db2010/irq/register.h"
#include "adapters/hardware/db2010/timer/register.h"
#include "lh/numeric/fixed/types.h"
#include "lh/address/types.h"
/**
 * @brief Inclusive linked image address.
 */
extern lh_uint8_t cnor_db2010_image_start[];
/**
 * @brief Exclusive linked image end.
 */
extern lh_uint8_t cnor_db2010_image_end[];
/**
 * @brief First native directory.
 */
extern lh_uint32_t cnor_db2010_page_directory[];
/**
 * @brief First coarse table pool.
 */
extern lh_uint32_t cnor_db2010_page_tables[];
/**
 * @brief Exclusive first table pool end.
 */
extern lh_uint32_t cnor_db2010_page_tables_end[];
/**
 * @brief Second native directory.
 */
extern lh_uint32_t cnor_db2010_process_directory[];
/**
 * @brief Second coarse table pool.
 */
extern lh_uint32_t cnor_db2010_process_tables[];
/**
 * @brief Exclusive second table pool end.
 */
extern lh_uint32_t cnor_db2010_process_tables_end[];

void
cnor_db2010_paging_layout(cnor_qemu_arm_memory_t *layout)
{
    layout->image_start = (lh_uintptr_t)cnor_db2010_image_start;
    layout->image_end = (lh_uintptr_t)cnor_db2010_image_end;
    layout->vector_end = CNOR_DB2010_ITCM_BYTES;
    layout->irq = CNOR_DB2010_IRQ_PRIMARY_MASK & ~(lh_uintptr_t)(CNOR_ARM_PAGE_SIZE - 1u);
    layout->timer = CNOR_DB2010_TIMER_CONTROL;
    layout->first.directory = cnor_db2010_page_directory;
    layout->first.tables = cnor_db2010_page_tables;
    layout->first.count =
        ((lh_uintptr_t)cnor_db2010_page_tables_end - (lh_uintptr_t)cnor_db2010_page_tables) /
        CNOR_ARM_TABLE_BYTES;
    layout->second.directory = cnor_db2010_process_directory;
    layout->second.tables = cnor_db2010_process_tables;
    layout->second.count =
        ((lh_uintptr_t)cnor_db2010_process_tables_end - (lh_uintptr_t)cnor_db2010_process_tables) /
        CNOR_ARM_TABLE_BYTES;
}
