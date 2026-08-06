#include "droid_beacon_scene.h"

#define ADD_SCENE(prefix, name, id) prefix##_scene_##name##_on_enter,
void (*const droid_beacon_scene_on_enter_handlers[])(void*) = {
#include "droid_beacon_scene_config.h"
};
#undef ADD_SCENE

#define ADD_SCENE(prefix, name, id) prefix##_scene_##name##_on_event,
bool (*const droid_beacon_scene_on_event_handlers[])(void* context, SceneManagerEvent event) = {
#include "droid_beacon_scene_config.h"
};
#undef ADD_SCENE

#define ADD_SCENE(prefix, name, id) prefix##_scene_##name##_on_exit,
void (*const droid_beacon_scene_on_exit_handlers[])(void* context) = {
#include "droid_beacon_scene_config.h"
};
#undef ADD_SCENE

const SceneManagerHandlers droid_beacon_scene_handlers = {
    .on_enter_handlers = droid_beacon_scene_on_enter_handlers,
    .on_event_handlers = droid_beacon_scene_on_event_handlers,
    .on_exit_handlers = droid_beacon_scene_on_exit_handlers,
    .scene_num = DroidBeaconSceneNum,
};
