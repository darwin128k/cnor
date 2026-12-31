/**
 * @file
 * @brief Scalar user syscall fixture exported by each CPU assembly stub.
 */
#ifndef CNOR_QEMU_PROGRAM_CALL_H
#define CNOR_QEMU_PROGRAM_CALL_H

#include "lh/numeric/fixed/types.h"

/**
 * @brief Invoke the test program's native user syscall gate.
 * @param[in] number Operation number.
 * @param[in] first First scalar argument.
 * @param[in] second Second scalar argument.
 * @param[out] value Writable result word in the user program's private stack.
 * @return Common status code.
 */
lh_uint32_t
cnor_qemu_program_call(lh_uint32_t number, lh_uint32_t first, lh_uint32_t second,
                       lh_uint32_t *value);

/**
 * @brief Freestanding compiled user entry, called by the native startup stub.
 */
void
cnor_qemu_program_main(void);

#endif /* CNOR_QEMU_PROGRAM_CALL_H */
