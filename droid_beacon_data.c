#include "droid_beacon_data.h"

/* clang-format off */
const DroidBeaconEntry droid_beacon_table[] = {
    {
        /* DL, WDW - Marketplace / outdoor areas */
        .name = "Marketplace/Outdoors",
        .adv_data = {0x02, 0x01, 0x06,
                     0x09, 0xFF, 0x83, 0x01, 0x0A, 0x04, 0x01, 0x02, 0xA6, 0x01},
        .adv_data_len = 13,
    },
    {
        /* DL, WDW - Behind Droid Depot */
        .name = "Behind Droid Depot",
        .adv_data = {0x02, 0x01, 0x06,
                     0x09, 0xFF, 0x83, 0x01, 0x0A, 0x04, 0x02, 0x02, 0xA6, 0x01},
        .adv_data_len = 13,
    },
    {
        /* DL, WDW - Resistance */
        .name = "Resistance",
        .adv_data = {0x02, 0x01, 0x06,
                     0x09, 0xFF, 0x83, 0x01, 0x0A, 0x04, 0x03, 0x02, 0xA6, 0x01},
        .adv_data_len = 13,
    },
    {
        /* DL, WDW - possibly Oga's entrance; sheet notes this could be
         * an alarm beacon rather than a true location beacon */
        .name = "Oga's (unconfirmed)",
        .adv_data = {0x02, 0x01, 0x06,
                     0x09, 0xFF, 0x83, 0x01, 0x0A, 0x04, 0x05, 0x02, 0xA6, 0x01},
        .adv_data_len = 13,
    },
    {
        /* WDW - Dok-Ondar's */
        .name = "Dok-Ondar's",
        .adv_data = {0x02, 0x01, 0x06,
                     0x09, 0xFF, 0x83, 0x01, 0x0A, 0x04, 0x06, 0x02, 0xA6, 0x01},
        .adv_data_len = 13,
    },
    {
        /* DL, WDW - First Order */
        .name = "First Order",
        .adv_data = {0x02, 0x01, 0x06,
                     0x09, 0xFF, 0x83, 0x01, 0x0A, 0x04, 0x07, 0x02, 0xA6, 0x01},
        .adv_data_len = 13,
    },
    {
        /* DL - Droid Depot itself (distinct payload from "Behind Droid Depot") */
        .name = "Droid Depot",
        .adv_data = {0x02, 0x01, 0x06,
                     0x09, 0xFF, 0x83, 0x01, 0x0A, 0x04, 0x03, 0x18, 0xBA, 0x01},
        .adv_data_len = 13,
    },
    {
        /* WDW - Marketplace (second, distinct variant) */
        .name = "Marketplace (WDW)",
        .adv_data = {0x02, 0x01, 0x06,
                     0x09, 0xFF, 0x83, 0x01, 0x0A, 0x04, 0x06, 0x18, 0xBA, 0x01},
        .adv_data_len = 13,
    },
    {
        /* DL, WDW - in front of Oga's; sheet notes this may be the
         * droid detector rather than a standard location beacon */
        .name = "Oga's Entrance",
        .adv_data = {0x02, 0x01, 0x06,
                     0x09, 0xFF, 0x83, 0x01, 0x0A, 0x04, 0x05, 0xFF, 0xA6, 0x01},
        .adv_data_len = 13,
    },
};
/* clang-format on */

const size_t droid_beacon_table_count =
    sizeof(droid_beacon_table) / sizeof(droid_beacon_table[0]);
