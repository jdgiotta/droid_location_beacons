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

extern const DroidBeaconEntry droid_beacon_table[];
extern const size_t droid_beacon_table_count;
#define DROID_BEACON_COUNT droid_beacon_table_count
