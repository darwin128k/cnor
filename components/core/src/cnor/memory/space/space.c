/**
 * @file
 * @brief Serialize selection through a native address-space operation.
 */
#include "cnor/memory/space.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_bool_t
cnor_space_init(cnor_space_t *space, cnor_space_select_fn_t select)
{
    if (!space || !select)
    {
        return lh_bool_false;
    }
    space->active = lh_null;
    space->select = select;
    return lh_bool_true;
}

lh_bool_t
cnor_space_select(cnor_space_t *space, void *next)
{
    if (!space || !space->select)
    {
        return lh_bool_false;
    }
    if (space->active == next)
    {
        return lh_bool_true;
    }
    if (!space->select(space->active, next))
    {
        return lh_bool_false;
    }
    space->active = next;
    return lh_bool_true;
}
