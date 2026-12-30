/**
 * @file
 * @brief Replaceable periodic timer backend.
 */
#ifndef CNOR_TIMER_BACKEND_H
#define CNOR_TIMER_BACKEND_H

#include "cnor/timer/program.h"
#include "cnor/timer/stop.h"

/**
 * @brief Required programming and stop operations plus backend context.
 */
struct cnor_timer_backend
{
    /**
     * @brief Program periodic deliveries.
     */
    cnor_timer_program_fn_t program;
    /**
     * @brief Stop periodic deliveries.
     */
    cnor_timer_stop_fn_t stop;
    /**
     * @brief Borrowed hardware state.
     */
    void *context;
};

/**
 * @brief Alias for the named backend structure.
 */
typedef struct cnor_timer_backend cnor_timer_backend_t;

#endif /* CNOR_TIMER_BACKEND_H */
