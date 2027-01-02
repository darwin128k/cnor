/**
 * @file
 * @brief Protected native module proof for Versatile/PB.
 */
#ifndef CNOR_ARM_VERSATILE_MODULE_H
#define CNOR_ARM_VERSATILE_MODULE_H

#include "cnor/boot/info.h"
#include "targets/arm/versatile/clock.h"
#include "targets/qemu/arm/memory/layout.h"
#include "lh/core/bool.h"

/**
 * @brief Stage and execute a module under supervisor write protection.
 * @param[in] boot Valid boot information.
 * @param[in] layout Prepared ARM memory layout.
 * @param[in,out] clock Stopped board clock, IRQs masked.
 * @return true after actual protected execution and release.
 */
lh_bool_t
cnor_versatile_module_probe(const cnor_boot_info_t *boot, const cnor_qemu_arm_memory_t *layout,
                            cnor_versatile_clock_t *clock);

#endif /* CNOR_ARM_VERSATILE_MODULE_H */
