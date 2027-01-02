/**
 * @file work.h
 * @brief Callback contract for the independent native module lifecycle fixture.
 */
#ifndef CNOR_QEMU_MODULE_WORK_H
#define CNOR_QEMU_MODULE_WORK_H

#include "cnor/irq/handler.h"
#include "cnor/timer/listener.h"
#include "cnor/time/deadline/handler.h"
#include "cnor/task/resume.h"
#include "targets/qemu/module/task/work.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Trusted mutable state shared with independently staged callback code.
 */
struct cnor_qemu_module_work
{
    /**
     * @brief IRQ callback address installed by module start.
     */
    cnor_irq_handler_fn_t irq;
    /**
     * @brief Timer listener address installed by module start.
     */
    cnor_timer_listener_fn_t timer;
    /**
     * @brief Deadline handler address installed by module start.
     */
    cnor_deadline_handler_fn_t deadline;
    /**
     * @brief Task resume address installed by module start.
     */
    cnor_task_resume_fn_t task;
    /**
     * @brief Number of IRQ deliveries.
     */
    volatile unsigned irqs;
    /**
     * @brief Last logical interrupt source.
     */
    volatile lh_u32_t source;
    /**
     * @brief Number of timer notifications.
     */
    volatile unsigned ticks;
    /**
     * @brief Number of deadline exposures.
     */
    unsigned deadlines;
    /**
     * @brief Last delivered deadline tick.
     */
    lh_u64_t now;
    /**
     * @brief Number of task intervals.
     */
    unsigned steps;
    /**
     * @brief Independent native stackful entry and its observations.
     */
    cnor_qemu_module_task_work_t stack;
};

/**
 * @typedef cnor_qemu_module_work_t
 * @brief Native module callback state.
 */
typedef struct cnor_qemu_module_work cnor_qemu_module_work_t;

#endif /* CNOR_QEMU_MODULE_WORK_H */
