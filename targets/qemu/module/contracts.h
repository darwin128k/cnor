/**
 * @file
 * @brief Shared fixture contract keys used by the C implementation and binary manifest.
 */
#ifndef CNOR_QEMU_MODULE_CONTRACTS_H
#define CNOR_QEMU_MODULE_CONTRACTS_H
/**
 * @brief Identity of the built-in provider.
 */
#ifndef CNOR_QEMU_MODULE_BASE_ID
#    define CNOR_QEMU_MODULE_BASE_ID 1
#endif
/**
 * @brief Identity of the native file-backed provider.
 */
#ifndef CNOR_QEMU_MODULE_DYNAMIC_ID
#    define CNOR_QEMU_MODULE_DYNAMIC_ID 2
#endif
/**
 * @brief Exact identity of the static provider contract.
 */
#ifndef CNOR_QEMU_MODULE_INPUT
#    define CNOR_QEMU_MODULE_INPUT "cnor.test.input"
#endif
/**
 * @brief Exact identity of the dynamic result contract.
 */
#ifndef CNOR_QEMU_MODULE_RESULT
#    define CNOR_QEMU_MODULE_RESULT "cnor.test.result"
#endif
/**
 * @brief Exact interface version for both fixture contracts.
 */
#ifndef CNOR_QEMU_MODULE_SERVICE_VERSION
#    define CNOR_QEMU_MODULE_SERVICE_VERSION 1
#endif
/**
 * @brief Fixed encoded contract name width, including the terminating zero.
 */
#ifndef CNOR_QEMU_MODULE_NAME_BYTES
#    define CNOR_QEMU_MODULE_NAME_BYTES 32
#endif
/**
 * @brief Runtime driver capability identity shared by the manifest and fixture.
 */
#ifndef CNOR_QEMU_MODULE_DRIVER
#    define CNOR_QEMU_MODULE_DRIVER "cnor.device.driver"
#endif
/**
 * @brief Synthetic device compatibility for the independent module fixture.
 */
#ifndef CNOR_QEMU_MODULE_COMPATIBLE
#    define CNOR_QEMU_MODULE_COMPATIBLE "cnor,test-device"
#endif
#endif
