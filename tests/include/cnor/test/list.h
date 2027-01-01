/**
 * @file
 * @brief The cases of a hosted test program, in one list.
 *
 * Every test program defines these two objects and nothing else that is public.
 * The shared `main` of the `cnor_test` library runs them,
 * and the build asks the program for the names: they are written down once.
 */
#ifndef CNOR_TEST_LIST_H
#define CNOR_TEST_LIST_H

#include <lh/core/size.h>
#include <lh/test/entry.h>

/**
 * @brief All cases of the program, in the order in which they run.
 */
extern const lh_test_entry_t cnor_test_list[];

/**
 * @brief Number of entries in ::cnor_test_list.
 */
extern const lh_usize_t cnor_test_list_count;

#endif /* CNOR_TEST_LIST_H */
