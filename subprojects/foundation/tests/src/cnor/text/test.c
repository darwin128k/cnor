/**
 * @file
 * @brief Bounded string termination and existing exact comparison tests.
 */
#include <stddef.h>
#include "cnor/text.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Fail the current test at a false assertion.
 */
#ifndef CHECK
#    define CHECK(x)                                                                               \
        do                                                                                         \
        {                                                                                          \
            if (!(x))                                                                              \
            {                                                                                      \
                fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Run selected text check.
 * @param[in] argc Argument count.
 * @param[in] argv Test case name.
 * @return Zero for success, one for failure.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    if (!strcmp(argv[1], "terminated"))
    {
        const char text[] = {'a', 'b', 0, 'c'};
        CHECK(cnor_text_terminated(text, sizeof(text)) == 3);
        CHECK(cnor_text_terminated(text, 3) == 3);
        CHECK(!cnor_text_terminated(text, 2));
        CHECK(!cnor_text_terminated(text, 0));
        CHECK(!cnor_text_terminated(NULL, 4));
        CHECK(cnor_text_terminated("", 1) == 1);
    }
    else if (!strcmp(argv[1], "equal"))
    {
        CHECK(cnor_text_equal("test", "test"));
        CHECK(!cnor_text_equal("test", "tests"));
        CHECK(!cnor_text_equal("test", "TEST"));
        CHECK(!cnor_text_equal("", ""));
        CHECK(!cnor_text_equal(NULL, "test"));
    }
    else
    {
        return 1;
    }
    return 0;
}
