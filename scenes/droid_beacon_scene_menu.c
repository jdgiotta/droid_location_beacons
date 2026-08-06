#include "../droid_beacon_i.h"

static void droid_beacon_scene_menu_submenu_callback(void* context, uint32_t index) {
    DroidBeaconApp* app = context;
    app->selected_beacon_index = index;
    scene_manager_handle_custom_event(app->scene_manager, index);
}

void droid_beacon_scene_menu_on_enter(void* context) {
    DroidBeaconApp* app = context;
    submenu_reset(app->submenu);
    submenu_set_header(app->submenu, "Select Location");

    for(size_t i = 0; i < DROID_BEACON_COUNT; i++) {
        submenu_add_item(
            app->submenu,
            droid_beacon_table[i].name,
            i,
            droid_beacon_scene_menu_submenu_callback,
            app);
    }

    submenu_set_selected_item(
        app->submenu, scene_manager_get_scene_state(app->scene_manager, DroidBeaconSceneMenu));

    view_dispatcher_switch_to_view(app->view_dispatcher, DroidBeaconViewMenu);
}

bool droid_beacon_scene_menu_on_event(void* context, SceneManagerEvent event) {
    DroidBeaconApp* app = context;
    bool consumed = false;

    if(event.type == SceneManagerEventTypeCustom) {
        app->selected_beacon_index = event.event;
        scene_manager_set_scene_state(
            app->scene_manager, DroidBeaconSceneMenu, event.event);
        scene_manager_next_scene(app->scene_manager, DroidBeaconSceneAdvertising);
        consumed = true;
    }

    return consumed;
}

void droid_beacon_scene_menu_on_exit(void* context) {
    DroidBeaconApp* app = context;
    submenu_reset(app->submenu);
}
