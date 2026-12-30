/**
 * @file
 * @brief Native selection of a processor address space.
 */
#ifndef CNOR_MEMORY_SPACE_SELECT_H
#define CNOR_MEMORY_SPACE_SELECT_H

#include "cnor/types/boolean.h"

/**
 * @brief Replace the active address space on this CPU.
 * @param[in,out] previous Native active space, NULL for flat addressing.
 * @param[in,out] next Native inactive space, NULL for flat addressing.
 * @return true on transition; false must leave the previous selection unchanged.
 */
typedef cnor_bool_t (*cnor_space_select_fn_t)(void *previous, void *next);

#endif /* CNOR_MEMORY_SPACE_SELECT_H */
