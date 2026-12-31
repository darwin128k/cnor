/**
 * @file
 * @brief Return only normalized scalar input events from a leased provider.
 */
#include "cnor/user/device/input.h"
#include "cnor/user/device/abi.h"
#include "cnor/input/source.h"
#include "cnor/types/numeric.h"

cnor_syscall_result_t
cnor_user_device_input(void *context, const void *provider, cnor_uint32_t argument)
{
    (void)context;
    const cnor_input_source_t *source = provider;
    cnor_syscall_result_t result = {CNOR_SYSCALL_RETURN, CNOR_SYSCALL_DENIED, 0};
    if (!source || !source->poll || argument)
    {
        return result;
    }
    cnor_input_event_t event;
    switch (source->poll(source->context, &event))
    {
    case CNOR_INPUT_EMPTY:
        result.status = CNOR_SYSCALL_UNAVAILABLE;
        break;
    case CNOR_INPUT_LOST:
        result.status = CNOR_SYSCALL_OK;
        result.value = CNOR_USER_INPUT_LOST;
        break;
    case CNOR_INPUT_EVENT:
        if (event.key > CNOR_KEY_UNKNOWN && event.key < CNOR_KEY_COUNT &&
            event.action >= CNOR_KEY_PRESS && event.action <= CNOR_KEY_REPEAT)
        {
            result.status = CNOR_SYSCALL_OK;
            result.value = ((cnor_uint32_t)event.action << CNOR_USER_INPUT_ACTION_SHIFT) |
                           (cnor_uint32_t)event.key;
        }
        break;
    default:
        break;
    }
    return result;
}
