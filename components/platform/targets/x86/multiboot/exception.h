/**
 * @file
 * @brief QEMU synchronous exception integration test.
 */
#ifndef CNOR_QEMU_EXCEPTION_H
#define CNOR_QEMU_EXCEPTION_H

#include "cnor/memory/virtual.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Trigger and recover from actual missing-page and write-protection faults and a breakpoint.
 * @param[in,out] space Active address space with the alias initially unmapped.
 * @param[in] frame Owned physical page already identity mapped and writable.
 * @return true after both faulting instructions retry and the breakpoint returns.
 *
 * Requires initialized native descriptor tables, masked IRQs and one CPU.
 */
cnor_bool_t
cnor_qemu_exception_test(cnor_virtual_t *space, cnor_uint64_t frame);

#endif /* CNOR_QEMU_EXCEPTION_H */
