/**
 * @file
 * @brief Timer lifecycle and event delivery without hardware dependencies.
 */
#include "cnor/timer.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_bool_t
cnor_timer_init(cnor_timer_t *timer, const cnor_timer_backend_t *backend)
{
    if (!timer || !backend || !backend->program || !backend->stop)
    {
        return CNOR_FALSE;
    }
    timer->backend = backend;
    timer->listener = CNOR_NULL;
    timer->context = CNOR_NULL;
    timer->active = CNOR_FALSE;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_timer_start(cnor_timer_t *timer, cnor_uint32_t frequency_hz, cnor_timer_listener_fn_t listener,
                 void *context)
{
    if (!timer || !timer->backend || timer->active || !frequency_hz || !listener ||
        !timer->backend->program(timer->backend->context, frequency_hz))
    {
        return CNOR_FALSE;
    }
    timer->listener = listener;
    timer->context = context;
    timer->active = CNOR_TRUE;
    return CNOR_TRUE;
}

void
cnor_timer_stop(cnor_timer_t *timer)
{
    if (timer && timer->active)
    {
        timer->active = CNOR_FALSE;
        timer->backend->stop(timer->backend->context);
        timer->listener = CNOR_NULL;
        timer->context = CNOR_NULL;
    }
}

cnor_bool_t
cnor_timer_notify(cnor_timer_t *timer)
{
    if (!timer || !timer->active || !timer->listener)
    {
        return CNOR_FALSE;
    }
    timer->listener(timer->context);
    return CNOR_TRUE;
}
