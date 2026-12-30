/**
 * @file
 * @brief Serialize selection through a native address-space operation.
 */
#include "cnor/memory/space.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_bool_t
cnor_space_init(cnor_space_t *space, cnor_space_select_fn_t select)
{
    if (!space || !select)
    {
        return CNOR_FALSE;
    }
    space->active = CNOR_NULL;
    space->select = select;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_space_select(cnor_space_t *space, void *next)
{
    if (!space || !space->select)
    {
        return CNOR_FALSE;
    }
    if (space->active == next)
    {
        return CNOR_TRUE;
    }
    if (!space->select(space->active, next))
    {
        return CNOR_FALSE;
    }
    space->active = next;
    return CNOR_TRUE;
}
