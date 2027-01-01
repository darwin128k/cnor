/**
 * @file
 * @brief Hosted PDI packet encoding and boundary tests.
 */
#include "adapters/hardware/db2010/pdi/packet.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Execute the selected packet encoding test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_db2010_pdi_packet_t packet;
    lh_u8_t bytes[CNOR_DB2010_PDI_PACKET_BYTES];
    for (lh_usize_t i = 0; i < sizeof(bytes); ++i)
    {
        bytes[i] = (lh_u8_t)(i + 1u);
    }
    if (!strcmp(selected, "window"))
    {
        const lh_u8_t window[] = {0x15, 0x48, 0x62};
        lh_test_require(test, cnor_db2010_pdi_pack(&packet, window, sizeof(window), 6));
        lh_test_require(test, packet.data[0] == 0x62481500 && packet.mask == 0xc0000000 &&
                                  packet.words == 1);
    }
    else if (!strcmp(selected, "latches"))
    {
        lh_test_require(test, cnor_db2010_pdi_pack(&packet, bytes, 5, 0x1f));
        lh_test_require(test, packet.data[0] == 0x05040302 && packet.data[1] == 0x01000000 &&
                                  packet.words == 2 && packet.mask == 0xf8000000);
    }
    else if (!strcmp(selected, "maximum"))
    {
        lh_test_require(test, cnor_db2010_pdi_pack(&packet, bytes, sizeof(bytes), 0xffffff));
        lh_test_require(test, packet.words == 6 && packet.mask == 0xffffff00 &&
                                  packet.data[0] == 0x18171615 && packet.data[5] == 0x04030201);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, cnor_db2010_pdi_pack(&packet, bytes, 1, 0));
        lh_test_require(test, !cnor_db2010_pdi_pack(NULL, bytes, 1, 0));
        lh_test_require(test, !cnor_db2010_pdi_pack(&packet, NULL, 1, 0));
        lh_test_require(test, !cnor_db2010_pdi_pack(&packet, bytes, 0, 0));
        lh_test_require(test, !cnor_db2010_pdi_pack(&packet, bytes, sizeof(bytes) + 1, 0));
        lh_test_require(test, !cnor_db2010_pdi_pack(&packet, bytes, 1, 2));
        lh_test_require(test,
                        packet.words == 1 && packet.mask == 0 && packet.data[0] == 0x01000000);
    }
    else if (!strcmp(selected, "roundtrip"))
    {
        for (lh_usize_t n = 1; n <= sizeof(bytes); ++n)
        {
            lh_u32_t mask = 0xaaaaaau & (((lh_u32_t)1u << n) - 1u);
            lh_test_require(test, cnor_db2010_pdi_pack(&packet, bytes, n, mask));
            for (lh_usize_t i = 0; i < n; ++i)
            {
                lh_usize_t reverse = n - 1u - i;
                lh_u8_t decoded = (lh_u8_t)(packet.data[reverse / 4] >> (8 * (3 - reverse % 4)));
                lh_test_require(test, decoded == bytes[i]);
                lh_test_require(test, ((packet.mask >> (32 - n + i)) & 1u) == ((mask >> i) & 1u));
            }
        }
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("pdi", "window", run_case),
    lh_test_entry_initializer("pdi", "latches", run_case),
    lh_test_entry_initializer("pdi", "maximum", run_case),
    lh_test_entry_initializer("pdi", "invalid", run_case),
    lh_test_entry_initializer("pdi", "roundtrip", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
