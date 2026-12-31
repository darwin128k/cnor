/**
 * @file
 * @brief Return only normalized scalar input events from a leased provider.
 */
#include "cnor/dev/user/input.h"
#include "cnor/dev/user/abi.h"
#include "cnor/dev/input/source.h"
#include "lh/numeric/fixed/types.h"

cnor_syscall_result_t
cnor_dev_user_input(void *context, const void *provider, lh_uint32_t argument)
{
    (void)context;
    const cnor_dev_input_source_t *source = provider;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    if (!source || !source->poll || argument)
    {
        return result;
    }
    cnor_dev_input_event_t event;
    switch (source->poll(source->context, &event))
    {
    case CNOR_DEV_INPUT_EMPTY:
        result.status = CNOR_SYSCALL_UNAVAILABLE;
        break;
    case CNOR_DEV_INPUT_LOST:
        result.status = CNOR_SYSCALL_OK;
        result.value = CNOR_DEV_USER_INPUT_LOST;
        break;
    case CNOR_DEV_INPUT_EVENT:
        if (event.key > CNOR_DEV_INPUT_KEY_UNKNOWN && event.key < CNOR_DEV_INPUT_KEY_COUNT &&
            event.action >= CNOR_DEV_INPUT_ACTION_PRESS &&
            event.action <= CNOR_DEV_INPUT_ACTION_REPEAT)
        {
            result.status = CNOR_SYSCALL_OK;
            result.value = ((lh_uint32_t)event.action << CNOR_DEV_USER_INPUT_ACTION_SHIFT) |
                           (lh_uint32_t)event.key;
        }
        break;
    default:
        break;
    }
    return result;
}
