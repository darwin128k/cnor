/**
 * @file
 * @brief Timer lifecycle and event delivery without hardware dependencies.
 */
#include "cnor/timer.h"
#include <stddef.h>

bool
cnor_timer_init(cnor_timer_t *timer, const cnor_timer_backend_t *backend)
{
    if (!timer || !backend || !backend->program || !backend->stop)
    {
        return false;
    }
    timer->backend = backend;
    timer->listener = NULL;
    timer->context = NULL;
    timer->active = false;
    return true;
}

bool
cnor_timer_start(cnor_timer_t *timer, uint32_t frequency_hz, cnor_timer_listener_fn_t listener,
                 void *context)
{
    if (!timer || !timer->backend || timer->active || !frequency_hz || !listener ||
        !timer->backend->program(timer->backend->context, frequency_hz))
    {
        return false;
    }
    timer->listener = listener;
    timer->context = context;
    timer->active = true;
    return true;
}

void
cnor_timer_stop(cnor_timer_t *timer)
{
    if (timer && timer->active)
    {
        timer->active = false;
        timer->backend->stop(timer->backend->context);
        timer->listener = NULL;
        timer->context = NULL;
    }
}

bool
cnor_timer_notify(cnor_timer_t *timer)
{
    if (!timer || !timer->active || !timer->listener)
    {
        return false;
    }
    timer->listener(timer->context);
    return true;
}
