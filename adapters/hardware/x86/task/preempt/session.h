/**
 * @file
 * @brief Single-CPU native preemption session.
 */
#ifndef CNOR_X86_PREEMPT_SESSION_H
#define CNOR_X86_PREEMPT_SESSION_H
#include "cnor/scheduler/quantum.h"

struct cnor_x86_preempt_task;

/**
 * @brief Bind a time slice to the task currently running on one CPU.
 *
 * Access and mutation happen with maskable interrupt delivery disabled.
 */
struct cnor_x86_preempt_session
{
    /**
     * @brief Event budget reset at each resume.
     */
    cnor_quantum_t quantum;
    /**
     * @brief Current preemptible task or NULL while on the scheduler stack.
     */
    struct cnor_x86_preempt_task *current;
    /**
     * @brief Unexpected suspension failure, latched until reinitialization.
     */
    bool failed;
};
/**
 * @brief Alias for native preemption session.
 */
typedef struct cnor_x86_preempt_session cnor_x86_preempt_session_t;
#endif
