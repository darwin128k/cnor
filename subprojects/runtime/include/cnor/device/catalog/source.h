/**
 * @file
 * @brief Device catalog aliases for the independent module source contract.
 */
#ifndef CNOR_DEVICE_CATALOG_SOURCE_H
#define CNOR_DEVICE_CATALOG_SOURCE_H

#include "cnor/module/source.h"
/**
 * @brief Complete image read callback used by the catalog.
 */
typedef cnor_module_source_read_fn_t cnor_device_catalog_read_fn_t;
/**
 * @brief Module source descriptor used by the catalog.
 */
typedef cnor_module_source_t cnor_device_catalog_source_t;

#endif /* CNOR_DEVICE_CATALOG_SOURCE_H */
