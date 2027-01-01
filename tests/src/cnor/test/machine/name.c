/**
 * @file
 * @brief Find the chosen test in the command line of a machine.
 */
#include "cnor/test/machine/name.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Beginning of the word that names the test.
 */
#ifndef CNOR_TEST_MACHINE_NAME_PREFIX
#    define CNOR_TEST_MACHINE_NAME_PREFIX "test="
#endif /* CNOR_TEST_MACHINE_NAME_PREFIX */

/**
 * @brief Skip a prefix.
 * @param[in] text Borrowed text.
 * @param[in] prefix Expected beginning.
 * @return Text after the prefix, or null if it begins differently.
 */
static const char *
skip_prefix(const char *text, const char *prefix)
{
    for (; *prefix; ++prefix, ++text)
    {
        if (*text != *prefix)
        {
            return lh_null;
        }
    }
    return text;
}

const char *
cnor_test_machine_name(const char *line)
{
    const char *name = lh_null;
    lh_bool_t begins = lh_bool_true;
    for (; line && *line; ++line)
    {
        const char *value = begins ? skip_prefix(line, CNOR_TEST_MACHINE_NAME_PREFIX) : lh_null;
        if (value)
        {
            name = value;
        }
        begins = *line == ' ';
    }
    return name && *name ? name : lh_null;
}
