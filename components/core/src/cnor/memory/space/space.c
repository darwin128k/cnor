/**
 * @file
 * @brief Serialize selection through a native address-space operation.
 */
#include "cnor/memory/space.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

lh_bool_t
cnor_space_init(cnor_space_t *space, cnor_space_select_fn_t select)
{
    if (!space || !select)
    {
        return LH_FALSE;
    }
    space->active = LH_NULL;
    space->select = select;
    return LH_TRUE;
}

lh_bool_t
cnor_space_select(cnor_space_t *space, void *next)
{
    if (!space || !space->select)
    {
        return LH_FALSE;
    }
    if (space->active == next)
    {
        return LH_TRUE;
    }
    if (!space->select(space->active, next))
    {
        return LH_FALSE;
    }
    space->active = next;
    return LH_TRUE;
}
