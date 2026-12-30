/**
 * @file
 * @brief State and callable contract for the independent native provider.
 */
#ifndef CNOR_QEMU_MODULE_PROVIDER_FIXTURE_H
#define CNOR_QEMU_MODULE_PROVIDER_FIXTURE_H

#include "targets/qemu/module/entry.h"
#include "targets/qemu/module/input.h"
#include "targets/qemu/module/contracts.h"
#include "cnor/types/boolean.h"

/**
 * @brief Trusted mutable storage for the independently loaded provider.
 */
struct cnor_qemu_module_provider
{
    /**
     * @brief Published input interface; callback set by native start.
     */
    cnor_qemu_module_input_t input;
    /**
     * @brief Active only while the provider is started.
     */
    cnor_bool_t active;
    /**
     * @brief Successful native starts.
     */
    unsigned starts;
    /**
     * @brief Successful native stops.
     */
    unsigned stops;
};
/**
 * @brief Alias for one provider fixture.
 */
typedef struct cnor_qemu_module_provider cnor_qemu_module_provider_t;

#endif /* CNOR_QEMU_MODULE_PROVIDER_FIXTURE_H */
