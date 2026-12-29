/**
 * @file
 * @brief Serialize selection through a native address-space operation.
 */
#include "cnor/memory/space.h"
#include <stddef.h>

bool
cnor_space_init(cnor_space_t *space, cnor_space_select_fn_t select)
{
    if (!space || !select)
    {
        return false;
    }
    space->active = NULL;
    space->select = select;
    return true;
}

bool
cnor_space_select(cnor_space_t *space, void *next)
{
    if (!space || !space->select)
    {
        return false;
    }
    if (space->active == next)
    {
        return true;
    }
    if (!space->select(space->active, next))
    {
        return false;
    }
    space->active = next;
    return true;
}
