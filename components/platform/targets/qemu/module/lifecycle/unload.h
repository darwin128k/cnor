/**
 * @file unload.h
 * @brief Unload attempt for the signed or unsigned native module fixture.
 */
#ifndef CNOR_QEMU_MODULE_LIFECYCLE_UNLOAD_H
#define CNOR_QEMU_MODULE_LIFECYCLE_UNLOAD_H

#include "lh/core/bool.h"

/**
 * @brief Attempt ordinary image or catalog unload while a live lease is held.
 * @return true only when unload reports busy.
 */
typedef lh_bool_t (*cnor_qemu_module_lifecycle_unload_fn_t)(void);

#endif /* CNOR_QEMU_MODULE_LIFECYCLE_UNLOAD_H */
