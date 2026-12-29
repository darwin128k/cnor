/**
 * @file
 * @brief i386 legacy 8259 controller adapter for the first timer experiment.
 */
#ifndef CNOR_X86_IRQ_PIC_H
#define CNOR_X86_IRQ_PIC_H
#include "cnor/irq.h"

/**
 * @brief Install the IRQ0 gate in the prepared shared descriptor table.
 *
 * @return true when the gate is installed.
 * The caller enters with interrupts disabled. Only IRQ0 may be unmasked.
 */
bool
cnor_x86_irq0_prepare(void);

/**
 * @brief Native assembly IRQ0 gate entry; do not call as a C function.
 */
void
cnor_x86_irq0_entry(void);

/**
 * @brief Wait for one interrupt and return with interrupts disabled.
 *
 * The STI/HLT sequence avoids a lost wake between enabling and sleeping.
 */
void
cnor_x86_irq_wait(void);

/**
 * @brief Remap both PICs, mask all sources and attach a dispatcher.
 * @param[in,out] dispatcher Borrowed dispatcher, which must remain live.
 */
void
cnor_x86_pic_prepare(cnor_irq_dispatcher_t *dispatcher);

/**
 * @brief Complete the delivered IRQ0 on the master PIC.
 * @param[in,out] context Unused controller context.
 * @param[in] source Controller-local source; only IRQ0 is supported.
 */
void
cnor_x86_pic_complete(void *context, uint32_t source);

/**
 * @brief Release the dispatcher reference with IRQ0 masked.
 */
void
cnor_x86_pic_detach(void);

/**
 * @brief Bridge the actual IRQ0 assembly entry to the portable dispatcher.
 */
void
cnor_x86_irq0_dispatch(void);
#endif
