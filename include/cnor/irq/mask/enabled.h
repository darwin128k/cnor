/**
 * @file
 * @brief Current-CPU interrupt mask query.
 */
#ifndef CNOR_IRQ_MASK_ENABLED_H
#define CNOR_IRQ_MASK_ENABLED_H
#include <stdbool.h>

/**
 * @brief Query whether normal maskable interrupt delivery is enabled.
 * @return true when enabled.
 */
typedef bool (*cnor_irq_enabled_fn_t)(void);
#endif
