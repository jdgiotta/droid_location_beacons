#pragma once

#include <gui/scene_manager.h>

#define ADD_SCENE(prefix, name, id) DroidBeaconScene##id,
typedef enum {
#include "droid_beacon_scene_config.h"
    DroidBeaconSceneNum,
} DroidBeaconScene;
#undef ADD_SCENE

extern const SceneManagerHandlers droid_beacon_scene_handlers;

#define ADD_SCENE(prefix, name, id) void prefix##_scene_##name##_on_enter(void*);
#include "droid_beacon_scene_config.h"
#undef ADD_SCENE

#define ADD_SCENE(prefix, name, id) \
    bool prefix##_scene_##name##_on_event(void* context, SceneManagerEvent event);
#include "droid_beacon_scene_config.h"
#undef ADD_SCENE

#define ADD_SCENE(prefix, name, id) void prefix##_scene_##name##_on_exit(void* context);
#include "droid_beacon_scene_config.h"
#undef ADD_SCENE
