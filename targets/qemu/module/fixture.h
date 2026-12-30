/**
 * @file
 * @brief Context contract for the independent native module smoke fixture.
 */
#ifndef CNOR_QEMU_MODULE_FIXTURE_H
#define CNOR_QEMU_MODULE_FIXTURE_H
#include "cnor/module/descriptor.h"
#include "cnor/device/driver.h"
#include "targets/qemu/module/contracts.h"

/**
 * @brief Expected sentinel before the module executes.
 */
#ifndef CNOR_QEMU_MODULE_COOKIE
#    define CNOR_QEMU_MODULE_COOKIE 0x13572468u
#endif
/**
 * @brief Sentinel set by the module's actual native start callback.
 */
#ifndef CNOR_QEMU_MODULE_STARTED
#    define CNOR_QEMU_MODULE_STARTED 0xc041a11eu
#endif
/**
 * @brief Sentinel set by the module's actual native stop callback.
 */
#ifndef CNOR_QEMU_MODULE_STOPPED
#    define CNOR_QEMU_MODULE_STOPPED 0xc041deadU
#endif
/**
 * @brief Read the current provider value.
 * @param[in] context Borrowed provider state.
 * @return Deterministic fixture value.
 */
typedef uint32_t (*cnor_qemu_module_value_fn_t)(const void *context);

/**
 * @brief Typed input capability with native callback and provider context.
 */
struct cnor_qemu_module_input
{
    /**
     * @brief Borrowed provider context.
     */
    const void *context;
    /**
     * @brief Read callback, only valid with a live service lease.
     */
    cnor_qemu_module_value_fn_t read;
};
/**
 * @brief Alias for the typed input interface.
 */
typedef struct cnor_qemu_module_input cnor_qemu_module_input_t;

/**
 * @brief Result capability owned and written by the loaded module.
 */
struct cnor_qemu_module_result
{
    /**
     * @brief Value observed by invoking the imported provider.
     */
    uint32_t value;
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
    uint32_t cookie;
    /**
     * @brief Number of successful native start calls.
     */
    uint32_t starts;
    /**
     * @brief Number of native stop calls.
     */
    uint32_t stops;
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
    cnor_driver_t driver;
    /**
     * @brief Number of successful native device probes.
     */
    unsigned probes;
    /**
     * @brief Number of successful native device removals.
     */
    unsigned removes;
};
/**
 * @brief Alias for the test module's C99 calling contract.
 */
typedef struct cnor_qemu_module_fixture cnor_qemu_module_fixture_t;

/**
 * @brief Independently linked native start callback.
 * @param[in,out] context Trusted fixture context.
 * @param[in] boot Valid boot information.
 * @return CNOR_OK after the expected native state change.
 */
cnor_status_t
cnor_native_module_start(void *context, const cnor_boot_info_t *boot);

/**
 * @brief Independently linked native stop callback.
 * @param[in,out] context Trusted fixture context.
 */
void
cnor_native_module_stop(void *context);
#endif
