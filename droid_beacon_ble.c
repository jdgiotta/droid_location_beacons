#include "droid_beacon_ble.h"

#include <furi_hal_bt.h>
#include <extra_beacon.h>
#include <furi_hal_random.h>
#include <furi.h>

#define TAG "DroidBeaconBLE"

static bool droid_beacon_active = false;

bool droid_beacon_ble_start(const DroidBeaconEntry* entry) {
    furi_assert(entry);

    if(droid_beacon_active) {
        droid_beacon_ble_stop();
    }

    if(!furi_hal_bt_extra_beacon_is_active()) {
        GapExtraBeaconConfig config = {
            .min_adv_interval_ms = 100,
            .max_adv_interval_ms = 150,
            .adv_channel_map = GapAdvChannelMapAll,
            .adv_power_level = GapAdvPowerLevel_0dBm,
            .address_type = GapAddressTypePublic,
        };
        /* Randomize the advertiser MAC so repeated broadcasts don't
         * collide with / get filtered as the same source. Optional -
         * comment out if you want a fixed address. */
        furi_hal_random_fill_buf(config.address, sizeof(config.address));
        config.address[0] |= 0xC0; /* static random address form */

        if(!furi_hal_bt_extra_beacon_set_config(&config)) {
            FURI_LOG_E(TAG, "Failed to set beacon config");
            return false;
        }
    }

    if(!furi_hal_bt_extra_beacon_set_data(entry->adv_data, entry->adv_data_len)) {
        FURI_LOG_E(TAG, "Failed to set beacon adv data for %s", entry->name);
        return false;
    }

    if(!furi_hal_bt_extra_beacon_start()) {
        FURI_LOG_E(TAG, "Failed to start beacon advertising");
        return false;
    }

    droid_beacon_active = true;
    return true;
}

void droid_beacon_ble_stop(void) {
    if(furi_hal_bt_extra_beacon_is_active()) {
        furi_hal_bt_extra_beacon_stop();
    }
    droid_beacon_active = false;
}

bool droid_beacon_ble_is_active(void) {
    return droid_beacon_active;
}
