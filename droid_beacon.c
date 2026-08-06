#include "droid_beacon_i.h"
#include "droid_beacon_ble.h"

static bool droid_beacon_app_custom_event_callback(void* context, uint32_t event) {
    DroidBeaconApp* app = context;
    return scene_manager_handle_custom_event(app->scene_manager, event);
}

static bool droid_beacon_app_back_event_callback(void* context) {
    DroidBeaconApp* app = context;
    return scene_manager_handle_back_event(app->scene_manager);
}

DroidBeaconApp* droid_beacon_app_alloc(void) {
    DroidBeaconApp* app = malloc(sizeof(DroidBeaconApp));

    app->gui = furi_record_open(RECORD_GUI);
    app->notifications = furi_record_open(RECORD_NOTIFICATION);

    app->view_dispatcher = view_dispatcher_alloc();
    app->scene_manager = scene_manager_alloc(&droid_beacon_scene_handlers, app);

    view_dispatcher_set_event_callback_context(app->view_dispatcher, app);
    view_dispatcher_set_custom_event_callback(
        app->view_dispatcher, droid_beacon_app_custom_event_callback);
    view_dispatcher_set_navigation_event_callback(
        app->view_dispatcher, droid_beacon_app_back_event_callback);

    app->submenu = submenu_alloc();
    view_dispatcher_add_view(
        app->view_dispatcher, DroidBeaconViewMenu, submenu_get_view(app->submenu));

    app->widget = widget_alloc();
    view_dispatcher_add_view(
        app->view_dispatcher, DroidBeaconViewAdvertising, widget_get_view(app->widget));

    app->selected_beacon_index = 0;
    app->advertising_active = false;

    view_dispatcher_attach_to_gui(app->view_dispatcher, app->gui, ViewDispatcherTypeFullscreen);

    return app;
}

void droid_beacon_app_free(DroidBeaconApp* app) {
    furi_assert(app);

    droid_beacon_ble_stop();

    view_dispatcher_remove_view(app->view_dispatcher, DroidBeaconViewMenu);
    view_dispatcher_remove_view(app->view_dispatcher, DroidBeaconViewAdvertising);
    submenu_free(app->submenu);
    widget_free(app->widget);

    view_dispatcher_free(app->view_dispatcher);
    scene_manager_free(app->scene_manager);

    furi_record_close(RECORD_NOTIFICATION);
    furi_record_close(RECORD_GUI);

    free(app);
}

int32_t droid_beacon_app(void* p) {
    UNUSED(p);
    DroidBeaconApp* app = droid_beacon_app_alloc();

    scene_manager_next_scene(app->scene_manager, DroidBeaconSceneMenu);
    view_dispatcher_run(app->view_dispatcher);

    droid_beacon_app_free(app);
    return 0;
}
