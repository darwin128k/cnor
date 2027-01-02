/**
 * @file
 * @brief Compatibility aliases for the format-independent image source contract.
 */
#ifndef CNOR_MODULE_SOURCE_H
#define CNOR_MODULE_SOURCE_H

#include "cnor/load/source.h"

/**
 * @typedef cnor_module_source_read_fn_t
 * @brief Complete image read callback used by module sources.
 */
typedef cnor_load_source_read_fn_t cnor_module_source_read_fn_t;

/**
 * @typedef cnor_module_source_t
 * @brief Image source descriptor used by the module resolver.
 */
typedef cnor_load_source_t cnor_module_source_t;

#endif /* CNOR_MODULE_SOURCE_H */
