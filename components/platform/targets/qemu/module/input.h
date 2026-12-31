/**
 * @file
 * @brief Independent shared native input service contract.
 */
#ifndef CNOR_QEMU_MODULE_INPUT_H
#define CNOR_QEMU_MODULE_INPUT_H

#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Read the current provider value.
 * @param[in] context Borrowed provider state.
 * @return Deterministic fixture value.
 */
typedef lh_u32_t (*cnor_qemu_module_value_fn_t)(const void *context);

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

#endif /* CNOR_QEMU_MODULE_INPUT_H */
