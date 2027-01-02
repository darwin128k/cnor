/**
 * @file
 * @brief Timer lifecycle and event delivery without hardware dependencies.
 */
#include "cnor/timer.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_bool_t
cnor_timer_init(cnor_timer_t *timer, const cnor_timer_backend_t *backend)
{
    if (!timer || !backend || !backend->program || !backend->stop)
    {
        return lh_bool_false;
    }
    timer->backend = backend;
    timer->listener = lh_null;
    timer->context = lh_null;
    timer->active = lh_bool_false;
    return lh_bool_true;
}

lh_bool_t
cnor_timer_start(cnor_timer_t *timer, lh_u32_t frequency_hz, cnor_timer_listener_fn_t listener,
                 void *context)
{
    if (!timer || !timer->backend || timer->active || !frequency_hz || !listener ||
        !timer->backend->program(timer->backend->context, frequency_hz))
    {
        return lh_bool_false;
    }
    timer->listener = listener;
    timer->context = context;
    timer->active = lh_bool_true;
    return lh_bool_true;
}

void
cnor_timer_stop(cnor_timer_t *timer)
{
    if (timer && timer->active)
    {
        timer->active = lh_bool_false;
        timer->backend->stop(timer->backend->context);
        timer->listener = lh_null;
        timer->context = lh_null;
    }
}

lh_bool_t
cnor_timer_stop_exact(cnor_timer_t *timer, cnor_timer_listener_fn_t listener, void *context)
{
    if (!timer || !timer->active || !listener || timer->listener != listener ||
        timer->context != context || !timer->backend || !timer->backend->stop)
    {
        return lh_bool_false;
    }
    cnor_timer_stop(timer);
    return lh_bool_true;
}

lh_bool_t
cnor_timer_notify(cnor_timer_t *timer)
{
    if (!timer || !timer->active || !timer->listener)
    {
        return lh_bool_false;
    }
    timer->listener(timer->context);
    return lh_bool_true;
}
