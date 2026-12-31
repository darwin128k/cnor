/**
 * @file
 * @brief Minimal real NOR-resident CNOR kernel entry and module lifecycle proof.
 */
#include "targets/arm/versatile/xip/entry.h"
#include "targets/arm/versatile/xip/layout.h"
#include "targets/qemu/arm/semihost.h"
#include "adapters/hardware/flash/nor/mapped/mapped.h"
#include "cnor/dev/flash/nor.h"
#include "cnor/dev/xip.h"
#include "cnor/kernel.h"
#include "lh/null.h"

/**
 * @brief Writable initialized data, physically placed in RAM.
 */
static volatile lh_uint32_t data_value = CNOR_ARM_VERSATILE_XIP_DATA_INITIAL;

/**
 * @brief Writable zero-initialized RAM state.
 */
static volatile lh_uint32_t bss_value;

/**
 * @brief Check and modify RAM while the module's code executes from flash.
 * @param[in,out] context Unused context.
 * @param[in] boot Validated boot handoff.
 * @return CNOR_OK after modifying RAM or CNOR_INVALID for incorrect placement/state.
 */
static cnor_status_t
cnor_arm_versatile_xip_module_start(void *context, const cnor_boot_info_t *boot)
{
    (void)context;
    if (!boot || data_value != CNOR_ARM_VERSATILE_XIP_DATA_INITIAL || bss_value != 0 ||
        (lh_uintptr_t)&data_value >= CNOR_ARM_VERSATILE_XIP_RAM_SIZE ||
        (lh_uintptr_t)&bss_value >= CNOR_ARM_VERSATILE_XIP_RAM_SIZE)
    {
        return CNOR_INVALID;
    }
    data_value = CNOR_ARM_VERSATILE_XIP_DATA_ACTIVE;
    bss_value = CNOR_ARM_VERSATILE_XIP_MODULE_ID;
    return CNOR_OK;
}

/**
 * @brief Restore the mutable state during normal module shutdown.
 * @param[in,out] context Unused context.
 */
static void
cnor_arm_versatile_xip_module_stop(void *context)
{
    (void)context;
    data_value = CNOR_ARM_VERSATILE_XIP_DATA_INITIAL;
    bss_value = 0;
}

/**
 * @brief Stop the synthetic machine after emitting the failed proof.
 * @param[in] message Null-terminated diagnostic.
 */
static void
cnor_arm_versatile_xip_fail(const char *message)
{
    cnor_arm_semihost_write(message);
    cnor_arm_semihost_exit(1u);
}

void
cnor_arm_versatile_xip_entry(void)
{
    cnor_flash_nor_mapped_t flash;
    const cnor_dev_xip_t mapping = {CNOR_ARM_VERSATILE_XIP_NOR_BASE,
                                    CNOR_ARM_VERSATILE_XIP_NOR_SIZE,
                                    CNOR_ARM_VERSATILE_XIP_ALIGNMENT};
    lh_uintptr_t text = (lh_uintptr_t)cnor_arm_versatile_xip_text_start;
    lh_uintptr_t end = (lh_uintptr_t)cnor_arm_versatile_xip_text_end;
    lh_uintptr_t pc = cnor_arm_versatile_xip_pc();
    lh_uintptr_t resolved;
    if (text != mapping.base || end <= text || pc < text || pc >= end ||
        !cnor_dev_xip_locate(&mapping, 0, end - text, &resolved) || resolved != text ||
        !cnor_flash_nor_mapped_init(&flash, mapping.base, mapping.length))
    {
        cnor_arm_versatile_xip_fail("XIP placement failed\n");
        return;
    }
    lh_uint8_t probe[CNOR_ARM_VERSATILE_XIP_PROBE_SIZE];
    const lh_uint8_t expected[CNOR_ARM_VERSATILE_XIP_PROBE_SIZE] = {'C', 'N', 'O', 'R'};
    lh_uintptr_t probe_address = (lh_uintptr_t)cnor_arm_versatile_xip_probe;
    if (probe_address < mapping.base ||
        !cnor_dev_flash_nor_read(&flash.nor, probe_address - mapping.base, probe, sizeof(probe)))
    {
        cnor_arm_versatile_xip_fail("NOR read failed\n");
        return;
    }
    for (lh_size_t i = 0; i < sizeof(probe); ++i)
    {
        if (probe[i] != expected[i])
        {
            cnor_arm_versatile_xip_fail("NOR content mismatch\n");
            return;
        }
    }
    cnor_arm_semihost_write("NOR read-array OK\n");
    const cnor_memory_range_t ranges[] = {
        {0, CNOR_ARM_VERSATILE_XIP_RAM_SIZE, CNOR_MEMORY_RESERVED},
        {CNOR_ARM_VERSATILE_XIP_NOR_BASE, CNOR_ARM_VERSATILE_XIP_NOR_SIZE, CNOR_MEMORY_RESERVED}};
    const cnor_boot_info_t boot = {CNOR_BOOT_VERSION, ranges, sizeof(ranges) / sizeof(ranges[0]),
                                   LH_NULL};
    const cnor_module_t module = {CNOR_MODULE_VERSION,
                                  CNOR_ARM_VERSATILE_XIP_MODULE_ID,
                                  LH_NULL,
                                  0,
                                  cnor_arm_versatile_xip_module_start,
                                  cnor_arm_versatile_xip_module_stop,
                                  LH_NULL};
    const cnor_module_t *modules[] = {&module};
    const cnor_module_t *started[sizeof(modules) / sizeof(modules[0])];
    cnor_module_session_t session = {started, sizeof(started) / sizeof(started[0]), 0};
    if (cnor_kernel_enter(&boot, &session, modules, sizeof(modules) / sizeof(modules[0])) !=
            CNOR_OK ||
        session.count != 1 || data_value != CNOR_ARM_VERSATILE_XIP_DATA_ACTIVE ||
        bss_value != CNOR_ARM_VERSATILE_XIP_MODULE_ID)
    {
        cnor_arm_versatile_xip_fail("XIP kernel entry failed\n");
        return;
    }
    cnor_modules_stop(&session);
    if (session.count || data_value != CNOR_ARM_VERSATILE_XIP_DATA_INITIAL || bss_value)
    {
        cnor_arm_versatile_xip_fail("XIP module shutdown failed\n");
        return;
    }
    cnor_arm_semihost_write("CNOR kernel XIP and writable RAM OK\n");
    cnor_arm_semihost_exit(0);
}
