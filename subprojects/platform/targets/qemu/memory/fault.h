/**
 * @file
 * @brief Common hardware fault retry probe.
 */
#ifndef CNOR_QEMU_MEMORY_FAULT_H
#define CNOR_QEMU_MEMORY_FAULT_H

#include "cnor/memory/virtual.h"
#include "cnor/exception.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Attach a native exception policy for the lifetime of the probe.
 * @param[in,out] dispatcher Initialized borrowed exception policy.
 * @return true if attached, false otherwise.
 */
typedef cnor_bool_t (*cnor_qemu_exception_attach_fn_t)(cnor_exception_dispatcher_t *dispatcher);

/**
 * @brief Detach the native exception policy.
 */
typedef void (*cnor_qemu_exception_detach_fn_t)(void);

/**
 * @brief Trigger and recover from actual missing-page and write-protection faults.
 * @param[in,out] space Active space with the alias initially unmapped.
 * @param[in] frame Writable identity-mapped physical frame.
 * @param[in] alias Initially unmapped, page-aligned test address.
 * @param[in] reports_direction Whether the CPU reports read/write direction.
 * @param[in] attach Native policy attachment operation.
 * @param[in] detach Native policy detachment operation.
 * @return true after both CPU instructions retry and the alias is unmapped.
 *
 * Requires native exception vectors, masked IRQs and one CPU.
 */
cnor_bool_t
cnor_qemu_fault_probe(cnor_virtual_t *space, cnor_uint64_t frame, cnor_uint64_t alias,
                      cnor_bool_t reports_direction, cnor_qemu_exception_attach_fn_t attach,
                      cnor_qemu_exception_detach_fn_t detach);

#endif /* CNOR_QEMU_MEMORY_FAULT_H */
