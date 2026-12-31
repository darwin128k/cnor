/**
 * @file
 * @brief Timer lifecycle and event delivery without hardware dependencies.
 */
#include "cnor/timer.h"
#include "lh/numeric/fixed/types.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

lh_bool_t
cnor_timer_init(cnor_timer_t *timer, const cnor_timer_backend_t *backend)
{
    if (!timer || !backend || !backend->program || !backend->stop)
    {
        return LH_FALSE;
    }
    timer->backend = backend;
    timer->listener = LH_NULL;
    timer->context = LH_NULL;
    timer->active = LH_FALSE;
    return LH_TRUE;
}

lh_bool_t
cnor_timer_start(cnor_timer_t *timer, lh_uint32_t frequency_hz, cnor_timer_listener_fn_t listener,
                 void *context)
{
    if (!timer || !timer->backend || timer->active || !frequency_hz || !listener ||
        !timer->backend->program(timer->backend->context, frequency_hz))
    {
        return LH_FALSE;
    }
    timer->listener = listener;
    timer->context = context;
    timer->active = LH_TRUE;
    return LH_TRUE;
}

void
cnor_timer_stop(cnor_timer_t *timer)
{
    if (timer && timer->active)
    {
        timer->active = LH_FALSE;
        timer->backend->stop(timer->backend->context);
        timer->listener = LH_NULL;
        timer->context = LH_NULL;
    }
}

lh_bool_t
cnor_timer_notify(cnor_timer_t *timer)
{
    if (!timer || !timer->active || !timer->listener)
    {
        return LH_FALSE;
    }
    timer->listener(timer->context);
    return LH_TRUE;
}
