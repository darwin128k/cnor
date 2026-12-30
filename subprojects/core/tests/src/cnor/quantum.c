/**
 * @file
 * @brief Hosted time-slice accounting tests.
 */
#include "cnor/scheduler/quantum.h"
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
 * @brief Execute the selected time-slice test.
 * @param[in] argc Argument count.
 * @param[in] argv Name of the selected test.
 * @return Zero for success, nonzero for failed or unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_quantum_t quantum;
    CHECK(argc == 2);
    CHECK(cnor_quantum_init(&quantum, 3));
    if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_quantum_init(&quantum, 0));
        CHECK(!cnor_quantum_init(NULL, 3));
        CHECK(!cnor_quantum_tick(NULL));
    }
    else if (!strcmp(argv[1], "budget"))
    {
        CHECK(!cnor_quantum_tick(&quantum));
        CHECK(!cnor_quantum_tick(&quantum));
        CHECK(cnor_quantum_tick(&quantum));
        CHECK(quantum.remaining == 0);
    }
    else if (!strcmp(argv[1], "reset"))
    {
        CHECK(!cnor_quantum_tick(&quantum));
        cnor_quantum_reset(&quantum);
        CHECK(quantum.remaining == 3);
        CHECK(!cnor_quantum_tick(&quantum));
        CHECK(!cnor_quantum_tick(&quantum));
        CHECK(cnor_quantum_tick(&quantum));
    }
    else if (!strcmp(argv[1], "single"))
    {
        CHECK(cnor_quantum_init(&quantum, 1));
        CHECK(cnor_quantum_tick(&quantum));
        CHECK(!cnor_quantum_tick(&quantum));
        cnor_quantum_reset(&quantum);
        CHECK(cnor_quantum_tick(&quantum));
    }
    else if (!strcmp(argv[1], "saturation"))
    {
        CHECK(cnor_quantum_init(&quantum, 1));
        CHECK(cnor_quantum_tick(&quantum));
        for (unsigned i = 0; i < 10; ++i)
        {
            CHECK(!cnor_quantum_tick(&quantum) && quantum.remaining == 0);
        }
    }
    else
    {
        return 2;
    }
    return 0;
}
