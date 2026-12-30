/**
 * @file
 * @brief Hosted bounded mailbox ownership and FIFO tests.
 */
#include "cnor/ipc.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Fail the current test if a condition is false.
 * @param[in] condition Assertion expression.
 */
#ifndef CHECK
#    define CHECK(condition)                                                                       \
        do                                                                                         \
        {                                                                                          \
            if (!(condition))                                                                      \
            {                                                                                      \
                fprintf(stderr, "line %d: %s\n", __LINE__, #condition);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Execute the selected mailbox test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_ipc_t box;
    cnor_ipc_message_t slots[2], result = {99, 99};
    CHECK(argc == 2);
    CHECK(cnor_ipc_init(&box, 1, slots, 2));
    if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_ipc_init(NULL, 1, slots, 2));
        CHECK(!cnor_ipc_init(&box, 0, slots, 2));
        CHECK(!cnor_ipc_init(&box, 1, NULL, 2));
        CHECK(!cnor_ipc_init(&box, 1, slots, 0));
        CHECK(!cnor_ipc_send(&box, 0, 5));
        CHECK(!cnor_ipc_send(NULL, 1, 5));
        CHECK(!cnor_ipc_receive(NULL, 1, &result));
        CHECK(!cnor_ipc_receive(&box, 1, NULL));
    }
    else if (!strcmp(argv[1], "empty"))
    {
        CHECK(!cnor_ipc_receive(&box, 1, &result));
        CHECK(result.sender == 99 && result.value == 99);
    }
    else if (!strcmp(argv[1], "ownership"))
    {
        CHECK(cnor_ipc_send(&box, 2, 42));
        CHECK(!cnor_ipc_receive(&box, 2, &result));
        CHECK(result.sender == 99 && result.value == 99);
        CHECK(cnor_ipc_receive(&box, 1, &result));
        CHECK(result.sender == 2 && result.value == 42);
    }
    else if (!strcmp(argv[1], "wrap"))
    {
        CHECK(cnor_ipc_send(&box, 2, 40));
        CHECK(cnor_ipc_send(&box, 3, 41));
        CHECK(!cnor_ipc_send(&box, 4, 42));
        CHECK(cnor_ipc_receive(&box, 1, &result));
        CHECK(result.sender == 2 && result.value == 40);
        CHECK(cnor_ipc_send(&box, 4, 42));
        CHECK(cnor_ipc_receive(&box, 1, &result));
        CHECK(result.sender == 3 && result.value == 41);
        CHECK(cnor_ipc_receive(&box, 1, &result));
        CHECK(result.sender == 4 && result.value == 42);
        CHECK(!cnor_ipc_receive(&box, 1, &result));
    }
    else
    {
        return 2;
    }
    return 0;
}
