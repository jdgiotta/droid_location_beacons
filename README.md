# Droid Beacon — Flipper Zero FAP skeleton

A Flipper Zero app for broadcasting Star Wars: Galaxy's Edge location
beacons (Droid Depot, Resistance, First Order, Oga's, Dok-Ondar's,
Marketplace, etc) so a paired Droid Depot droid reacts as if it were
near that physical marker.

## Status

Working menu + BLE advertiser, now loaded with real location beacon
payloads sourced from the public "Galaxy's Edge Research" spreadsheet
(manufacturer ID `0x0183` + the documented 6-byte payload for each
location). One row from that sheet — `0x0A040402A601` — was
intentionally left out, since the sheet itself notes it has never
actually been observed in captured data.

Two entries are labeled `(unconfirmed)` in the table because the
source sheet flags uncertainty about them (e.g. one payload might be
an alarm beacon rather than a true location beacon). Worth verifying
against your own capture if a droid doesn't react as expected from
those.

## Verifying / capturing your own payloads

If you want to confirm the sheet's data yourself, add new locations,
or check for changes (Disney has occasionally updated beacon
firmware):

1. **Capture in-park** — use an nRF52840 dongle + Wireshark (with the
   nRF Sniffer for Bluetooth LE plugin), a Bluefruit LE Sniffer, or a
   Flipper running a BLE sniffer app, near the physical beacon posts
   (they're mounted at Droid Depot, Oga's Cantina entrance, the
   Falcon queue, etc). Filter for non-connectable ADV_NONCONN_IND
   packets and look for repeating manufacturer-specific data (AD type
   `0xFF`) — Disney's company ID and payload structure is consistent
   across all their beacons, only the location/zone bytes change.
2. **Cross-check the source sheet** — it's actively maintained by
   hobbyists, so it's worth revisiting for new locations or
   corrections over time.
3. To edit, update the `adv_data` arrays in `droid_beacon_data.h`
   (keep `adv_data_len` in sync) and rename entries as needed.

## Structure

```
droid_beacon/
├── application.fam              # FAP manifest
├── droid_beacon.c                # entry point, alloc/free
├── droid_beacon_i.h               # app struct
├── droid_beacon_data.h            # beacon name -> payload table (EDIT THIS)
├── droid_beacon_ble.h/.c          # thin wrapper over furi_hal_bt_extra_beacon
├── scenes/
│   ├── droid_beacon_scene_config.h
│   ├── droid_beacon_scene.c/.h
│   ├── droid_beacon_scene_menu.c         # pick a beacon from a list
│   └── droid_beacon_scene_advertising.c  # start/stop broadcasting it
└── images/                        # put a 10x10px .png icon here as
                                    # droid_beacon_10px.png
```

## Building

Standard ufbt workflow:

```bash
pip install ufbt --break-system-packages
cd droid_beacon
ufbt          # builds the .fap
ufbt launch   # builds + pushes to a connected Flipper + launches it
```

Or drop the folder into `applications_user/droid_beacon` in a full
firmware source checkout (Momentum/Unleashed/official) and build with
`./fbt fap_droid_beacon`.

You'll need a 10x10px 1-bit `.png` at `images/droid_beacon_10px.png`
for the app icon — any placeholder works for testing.

## How it works

- `droid_beacon_ble_start()` uses the firmware's "extra beacon" API
  (`furi_hal_bt_extra_beacon_*`) — the same low-level mechanism apps
  like BLE Spam use — to advertise a fixed, non-connectable payload on
  a 100–150ms interval.
- The menu scene lists entries from `droid_beacon_table`; selecting
  one moves to the advertising scene.
- The advertising scene shows status and a Start/Stop button (center
  D-pad / OK). Leaving the screen (Back) automatically stops
  advertising so you don't leave it running unintentionally.

## Etiquette note

This broadcasts real BLE advertising packets in a public space.
Non-connectable beacon advertising at normal intervals is low-impact,
but be considerate — don't blast it continuously in crowded areas, and
this is obviously for personal droid-interaction fun, not for
interfering with the park's actual beacon infrastructure or other
guests' devices.
