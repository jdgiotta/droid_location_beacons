#include "../droid_beacon_i.h"
#include "../droid_beacon_ble.h"

typedef enum {
    DroidBeaconAdvertisingEventToggle,
} DroidBeaconAdvertisingEvent;

static void
    droid_beacon_scene_advertising_widget_callback(GuiButtonType result, InputType type, void* context);

static void droid_beacon_scene_advertising_update_widget(DroidBeaconApp* app) {
    const DroidBeaconEntry* entry = &droid_beacon_table[app->selected_beacon_index];

    widget_reset(app->widget);

    FuriString* text = furi_string_alloc();
    furi_string_printf(
        text,
        "%s\n\n%s\n\n%d bytes",
        entry->name,
        app->advertising_active ? "Status: BROADCASTING" : "Status: stopped",
        (int)entry->adv_data_len);

    widget_add_text_box_element(
        app->widget, 0, 0, 128, 48, AlignCenter, AlignCenter, furi_string_get_cstr(text), false);
    furi_string_free(text);

    widget_add_button_element(
        app->widget,
        GuiButtonTypeCenter,
        app->advertising_active ? "Stop" : "Start",
        droid_beacon_scene_advertising_widget_callback,
        app);
}

static void droid_beacon_scene_advertising_widget_callback(
    GuiButtonType result,
    InputType type,
    void* context) {
    DroidBeaconApp* app = context;
    if(type == InputTypeShort && result == GuiButtonTypeCenter) {
        view_dispatcher_send_custom_event(
            app->view_dispatcher, DroidBeaconAdvertisingEventToggle);
    }
}

void droid_beacon_scene_advertising_on_enter(void* context) {
    DroidBeaconApp* app = context;
    app->advertising_active = droid_beacon_ble_is_active();
    droid_beacon_scene_advertising_update_widget(app);
    view_dispatcher_switch_to_view(app->view_dispatcher, DroidBeaconViewAdvertising);
}

bool droid_beacon_scene_advertising_on_event(void* context, SceneManagerEvent event) {
    DroidBeaconApp* app = context;
    bool consumed = false;

    if(event.type == SceneManagerEventTypeCustom &&
       event.event == DroidBeaconAdvertisingEventToggle) {
        const DroidBeaconEntry* entry = &droid_beacon_table[app->selected_beacon_index];

        if(app->advertising_active) {
            droid_beacon_ble_stop();
            app->advertising_active = false;
        } else {
            app->advertising_active = droid_beacon_ble_start(entry);
        }

        notification_message(
            app->notifications,
            app->advertising_active ? &sequence_success : &sequence_error);

        droid_beacon_scene_advertising_update_widget(app);
        consumed = true;
    } else if(event.type == SceneManagerEventTypeBack) {
        /* Stop broadcasting when leaving the screen so we don't keep
         * spamming a beacon in the background unintentionally. */
        droid_beacon_ble_stop();
        app->advertising_active = false;
    }

    return consumed;
}

void droid_beacon_scene_advertising_on_exit(void* context) {
    DroidBeaconApp* app = context;
    widget_reset(app->widget);
}
