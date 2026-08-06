#pragma once

#include <stdint.h>
#include <stddef.h>

/*
 * Location beacon payloads sourced from the public "Galaxy's Edge
 * Research" reference spreadsheet, which documents the manufacturer-
 * specific data broadcast by BLE beacons throughout Galaxy's Edge
 * (Disneyland / Walt Disney World).
 *
 * All entries use manufacturer ID 0x0183 (little-endian bytes 0x83,
 * 0x01 in the AD structure), followed by the 6-byte location payload
 * from the sheet's "Data" column.
 *
 * adv_data is the full raw advertising payload (AD structures
 * concatenated): a Flags AD, then a Manufacturer Specific Data AD:
 *   [len][0xFF][company_id_lo][company_id_hi][...6 payload bytes...]
 *
 * Some entries below are marked uncertain/unconfirmed per the source
 * sheet's own notes - kept for reference but worth verifying against
 * your own captures if the droid doesn't react as expected.
 */

#define DROID_BEACON_MAX_NAME_LEN 32
#define DROID_BEACON_MAX_ADV_LEN  31

typedef struct {
    char name[DROID_BEACON_MAX_NAME_LEN];
    uint8_t adv_data[DROID_BEACON_MAX_ADV_LEN];
    size_t adv_data_len;
} DroidBeaconEntry;

/* clang-format off */
static const DroidBeaconEntry droid_beacon_table[] = {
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

#define DROID_BEACON_COUNT (sizeof(droid_beacon_table) / sizeof(droid_beacon_table[0]))
