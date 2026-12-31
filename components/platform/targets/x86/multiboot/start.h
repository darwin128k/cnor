/**
 * @file
 * @brief QEMU PC composition entry.
 */
#ifndef CNOR_QEMU_START_H
#define CNOR_QEMU_START_H

#include "cnor/types/numeric.h"

/**
 * @brief Compose the loader adapter, UART backend and portable kernel.
 * @param[in] magic Loader-provided magic value.
 * @param[in] information Physical address of the trusted loader information.
 */
void
cnor_qemu_entry(cnor_uint32_t magic, cnor_uint32_t information);

#endif /* CNOR_QEMU_START_H */
