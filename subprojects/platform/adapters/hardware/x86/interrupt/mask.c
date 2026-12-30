/**
 * @file
 * @brief Bind x86 maskable interrupt flag operations.
 */
#include "adapters/hardware/x86/interrupt/mask.h"

const cnor_irq_mask_backend_t cnor_x86_irq_mask_backend = {
    cnor_x86_interrupt_enable, cnor_x86_interrupt_disable, cnor_x86_interrupt_enabled};
