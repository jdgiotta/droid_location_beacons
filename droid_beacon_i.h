#pragma once

#include <furi.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <gui/modules/submenu.h>
#include <gui/modules/widget.h>
#include <notification/notification_messages.h>

#include "scenes/droid_beacon_scene.h"
#include "droid_beacon_data.h"

typedef enum {
    DroidBeaconViewMenu,
    DroidBeaconViewAdvertising,
} DroidBeaconView;

typedef struct {
    Gui* gui;
    NotificationApp* notifications;
    ViewDispatcher* view_dispatcher;
    SceneManager* scene_manager;

    Submenu* submenu;
    Widget* widget;

    size_t selected_beacon_index;
    bool advertising_active;
} DroidBeaconApp;

DroidBeaconApp* droid_beacon_app_alloc(void);
void droid_beacon_app_free(DroidBeaconApp* app);
