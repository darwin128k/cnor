/**
 * @file
 * @brief Find the chosen test in the command line of a machine.
 */
#ifndef CNOR_TEST_MACHINE_NAME_H
#define CNOR_TEST_MACHINE_NAME_H

/**
 * @brief Find the last word `test=` and return what follows it.
 *
 * A loader puts the path of the image before the words of the user,
 * therefore other words are skipped.
 * @param[in] line Borrowed command line, or null if the machine has none.
 * @return The rest of @p line after the word, or null if it is missing or empty.
 */
const char *
cnor_test_machine_name(const char *line);

#endif /* CNOR_TEST_MACHINE_NAME_H */
