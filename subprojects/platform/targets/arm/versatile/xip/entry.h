/**
 * @file
 * @brief Linker and entry declarations for the NOR XIP composition.
 */
#ifndef CNOR_ARM_VERSATILE_XIP_ENTRY_H
#define CNOR_ARM_VERSATILE_XIP_ENTRY_H

#include "cnor/types/address.h"
#include "cnor/types/numeric.h"

/**
 * @brief First byte of actual NOR-resident executable code.
 */
extern const cnor_uint8_t cnor_arm_versatile_xip_text_start[];

/**
 * @brief One-past-end address of NOR-resident executable code.
 */
extern const cnor_uint8_t cnor_arm_versatile_xip_text_end[];

/**
 * @brief Address of the independently replaceable NOR data probe.
 */
extern const cnor_uint8_t cnor_arm_versatile_xip_probe[];

/**
 * @brief Return the current ARM program counter from the flash-resident routine.
 * @return Actual native execution address.
 */
cnor_uintptr_t
cnor_arm_versatile_xip_pc(void);

/**
 * @brief Validate ROM/RAM placement and enter the portable kernel.
 */
void
cnor_arm_versatile_xip_entry(void);

#endif /* CNOR_ARM_VERSATILE_XIP_ENTRY_H */
