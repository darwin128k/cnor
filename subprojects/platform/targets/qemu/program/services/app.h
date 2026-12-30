/**
 * @file
 * @brief Independent user application exercising granted scalar device operations.
 */
#ifndef CNOR_QEMU_PROGRAM_SERVICES_APP_H
#define CNOR_QEMU_PROGRAM_SERVICES_APP_H

#include "cnor/types/boolean.h"

/**
 * @brief Receive a button press and release, then submit a checked rectangle.
 * @return true only after successful calls and rejection of invalid ones.
 */
cnor_bool_t
cnor_qemu_program_services(void);

#endif /* CNOR_QEMU_PROGRAM_SERVICES_APP_H */
