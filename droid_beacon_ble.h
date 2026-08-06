#pragma once

#include <stdbool.h>
#include "droid_beacon_data.h"

/*
 * Starts broadcasting the given beacon entry's raw advertising payload
 * using the Flipper's nRF52840 "extra beacon" API (the same mechanism
 * used by apps like BLE Spam). This is non-connectable advertising only.
 *
 * Returns true on success.
 */
bool droid_beacon_ble_start(const DroidBeaconEntry* entry);

/* Stops advertising and restores the radio to its normal idle state. */
void droid_beacon_ble_stop(void);

/* Returns true if a beacon is currently being advertised. */
bool droid_beacon_ble_is_active(void);
