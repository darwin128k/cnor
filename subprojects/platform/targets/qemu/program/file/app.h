/**
 * @file
 * @brief Independent unprivileged user file syscall fixture.
 */
#ifndef CNOR_QEMU_PROGRAM_FILE_APP_H
#define CNOR_QEMU_PROGRAM_FILE_APP_H

#include "cnor/types/boolean.h"

/**
 * @brief Exercise file open, permissions, transfers, seek and terminal close.
 * @return true on exact round trip and rejection of invalid requests.
 */
cnor_bool_t
cnor_qemu_program_file_app(void);

#endif /* CNOR_QEMU_PROGRAM_FILE_APP_H */
