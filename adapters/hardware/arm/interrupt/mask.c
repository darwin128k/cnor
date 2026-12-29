/**
 * @file
 * @brief Bind ARM normal interrupt mask operations.
 */
#include "adapters/hardware/arm/interrupt/entry.h"

const cnor_irq_mask_backend_t cnor_arm_irq_mask_backend = {
    cnor_arm_irq_enable, cnor_arm_irq_disable, cnor_arm_irq_enabled};
