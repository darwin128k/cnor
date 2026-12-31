/**
 * @file
 * @brief Focused tests for the independent memory/view contract.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/memory/view.h"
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
 * @brief Run the selected focused contract test.
 * @param[in] argc Argument count.
 * @param[in] argv Test case name.
 * @return Zero for success, one for failure.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    uint8_t data[] = {1, 2, 3, 4};
    if (!strcmp(argv[1], "read"))
    {
        CHECK(cnor_memory_view_read(data, sizeof(data), 1, 2) == data + 1);
        CHECK(cnor_memory_view_read(data, sizeof(data), 0, sizeof(data)) == data);
        CHECK(!cnor_memory_view_read(data, sizeof(data), 3, 2));
        CHECK(!cnor_memory_view_read(data, sizeof(data), SIZE_MAX, 0));
        CHECK(!cnor_memory_view_read(data, sizeof(data), 1, SIZE_MAX));
    }
    else if (!strcmp(argv[1], "write"))
    {
        uint8_t *view = cnor_memory_view_write(data, sizeof(data), 1, 2);
        CHECK(view == data + 1);
        view[0] = 8;
        view[1] = 9;
        CHECK(data[0] == 1 && data[1] == 8 && data[2] == 9 && data[3] == 4);
        CHECK(!cnor_memory_view_write(data, sizeof(data), 2, SIZE_MAX));
        CHECK(!cnor_memory_view_write(data, sizeof(data), SIZE_MAX, 0));
    }
    else if (!strcmp(argv[1], "empty"))
    {
        CHECK(cnor_memory_view_read(data, sizeof(data), sizeof(data), 0) == data + sizeof(data));
        CHECK(cnor_memory_view_write(data, sizeof(data), sizeof(data), 0) == data + sizeof(data));
        CHECK(cnor_memory_view_read(data, 0, 0, 0) == data);
        CHECK(!cnor_memory_view_read(NULL, 0, 0, 0));
        CHECK(!cnor_memory_view_write(NULL, 4, 0, 1));
    }
    else
    {
        return 1;
    }
    return 0;
}
