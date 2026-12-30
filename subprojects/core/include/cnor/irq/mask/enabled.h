/**
 * @file
 * @brief Current-CPU interrupt mask query.
 */
#ifndef CNOR_IRQ_MASK_ENABLED_H
#define CNOR_IRQ_MASK_ENABLED_H

#include "cnor/types/boolean.h"

/**
 * @brief Query whether normal maskable interrupt delivery is enabled.
 * @return true when enabled.
 */
typedef cnor_bool_t (*cnor_irq_enabled_fn_t)(void);

#endif /* CNOR_IRQ_MASK_ENABLED_H */
