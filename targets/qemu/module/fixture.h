/**
 * @file
 * @brief Context contract for the independent native module smoke fixture.
 */
#ifndef CNOR_QEMU_MODULE_FIXTURE_H
#define CNOR_QEMU_MODULE_FIXTURE_H
#include "cnor/module/descriptor.h"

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
