/**
 * @file
 * @brief Hosted PDI packet encoding and boundary tests.
 */
#include "adapters/hardware/db2010/pdi/packet.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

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
 * @brief Execute the selected packet encoding test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    cnor_db2010_pdi_packet_t packet;
    uint8_t bytes[CNOR_DB2010_PDI_PACKET_BYTES];
    CHECK(argc == 2);
    for (size_t i = 0; i < sizeof(bytes); ++i)
    {
        bytes[i] = (uint8_t)(i + 1u);
    }
    if (!strcmp(argv[1], "window"))
    {
        const uint8_t window[] = {0x15, 0x48, 0x62};
        CHECK(cnor_db2010_pdi_pack(&packet, window, sizeof(window), 6));
        CHECK(packet.data[0] == 0x62481500 && packet.mask == 0xc0000000 && packet.words == 1);
    }
    else if (!strcmp(argv[1], "latches"))
    {
        CHECK(cnor_db2010_pdi_pack(&packet, bytes, 5, 0x1f));
        CHECK(packet.data[0] == 0x05040302 && packet.data[1] == 0x01000000 && packet.words == 2 &&
              packet.mask == 0xf8000000);
    }
    else if (!strcmp(argv[1], "maximum"))
    {
        CHECK(cnor_db2010_pdi_pack(&packet, bytes, sizeof(bytes), 0xffffff));
        CHECK(packet.words == 6 && packet.mask == 0xffffff00 && packet.data[0] == 0x18171615 &&
              packet.data[5] == 0x04030201);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(cnor_db2010_pdi_pack(&packet, bytes, 1, 0));
        CHECK(!cnor_db2010_pdi_pack(NULL, bytes, 1, 0));
        CHECK(!cnor_db2010_pdi_pack(&packet, NULL, 1, 0));
        CHECK(!cnor_db2010_pdi_pack(&packet, bytes, 0, 0));
        CHECK(!cnor_db2010_pdi_pack(&packet, bytes, sizeof(bytes) + 1, 0));
        CHECK(!cnor_db2010_pdi_pack(&packet, bytes, 1, 2));
        CHECK(packet.words == 1 && packet.mask == 0 && packet.data[0] == 0x01000000);
    }
    else if (!strcmp(argv[1], "roundtrip"))
    {
        for (size_t n = 1; n <= sizeof(bytes); ++n)
        {
            uint32_t mask = 0xaaaaaau & (((uint32_t)1u << n) - 1u);
            CHECK(cnor_db2010_pdi_pack(&packet, bytes, n, mask));
            for (size_t i = 0; i < n; ++i)
            {
                size_t reverse = n - 1u - i;
                uint8_t decoded = (uint8_t)(packet.data[reverse / 4] >> (8 * (3 - reverse % 4)));
                CHECK(decoded == bytes[i]);
                CHECK(((packet.mask >> (32 - n + i)) & 1u) == ((mask >> i) & 1u));
            }
        }
    }
    else
    {
        return 2;
    }
    return 0;
}
