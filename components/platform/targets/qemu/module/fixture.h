/**
 * @file
 * @brief Context contract for the independent native module smoke fixture.
 */
#ifndef CNOR_QEMU_MODULE_FIXTURE_H
#define CNOR_QEMU_MODULE_FIXTURE_H

#include "targets/qemu/module/entry.h"
#include "targets/qemu/module/input.h"
#include "cnor/dev/driver.h"
#include "targets/qemu/module/contracts.h"
#include "targets/qemu/module/work.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Sentinel set by the module's actual native start callback.
 */
#ifndef CNOR_QEMU_MODULE_STARTED
#    define CNOR_QEMU_MODULE_STARTED 0xc041a11eu
#endif /* CNOR_QEMU_MODULE_STARTED */
/**
 * @brief Sentinel set by the module's actual native stop callback.
 */
#ifndef CNOR_QEMU_MODULE_STOPPED
#    define CNOR_QEMU_MODULE_STOPPED 0xc041deadU
#endif /* CNOR_QEMU_MODULE_STOPPED */
/**
 * @brief Result capability owned and written by the loaded module.
 */
struct cnor_qemu_module_result
{
    /**
     * @brief Value observed by invoking the imported provider.
     */
    lh_u32_t value;
};
/**
 * @brief Alias for the versioned result interface.
 */
typedef struct cnor_qemu_module_result cnor_qemu_module_result_t;

/**
 * @brief Trusted caller-owned mutable context for the fixture.
 */
struct cnor_qemu_module_fixture
{
    /**
     * @brief Callback-written sentinel.
     */
    lh_u32_t cookie;
    /**
     * @brief Number of successful native start calls.
     */
    lh_u32_t starts;
    /**
     * @brief Number of native stop calls.
     */
    lh_u32_t stops;
    /**
     * @brief Import slot populated by the runtime before callback entry.
     */
    const void *input;
    /**
     * @brief Exported interface object, initialized by module start.
     */
    cnor_qemu_module_result_t result;
    /**
     * @brief Driver capability populated by the independently compiled module.
     */
    cnor_dev_driver_t driver;
    /**
     * @brief Number of successful native device probes.
     */
    unsigned probes;
    /**
     * @brief Number of successful native device removals.
     */
    unsigned removes;
    /**
     * @brief Native callback state populated by module start.
     */
    cnor_qemu_module_work_t work;
};
/**
 * @brief Alias for the test module's C11 calling contract.
 */
typedef struct cnor_qemu_module_fixture cnor_qemu_module_fixture_t;

#endif /* CNOR_QEMU_MODULE_FIXTURE_H */
