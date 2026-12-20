#include "easyflip_scene.h"

// Generate scene on_enter handlers array
#define ADD_SCENE(prefix, name, id) prefix##_scene_##name##_on_enter,
void (*const easyflip_scene_on_enter_handlers[])(void*) = {
#include "easyflip_scene_config.h"
};
#undef ADD_SCENE

// Generate scene on_event handlers array
#define ADD_SCENE(prefix, name, id) prefix##_scene_##name##_on_event,
bool (*const easyflip_scene_on_event_handlers[])(void* context, SceneManagerEvent event) = {
#include "easyflip_scene_config.h"
};
#undef ADD_SCENE

// Generate scene on_exit handlers array
#define ADD_SCENE(prefix, name, id) prefix##_scene_##name##_on_exit,
void (*const easyflip_scene_on_exit_handlers[])(void* context) = {
#include "easyflip_scene_config.h"
};
#undef ADD_SCENE

const SceneManagerHandlers easyflip_scene_handlers = {
    .on_enter_handlers = easyflip_scene_on_enter_handlers,
    .on_event_handlers = easyflip_scene_on_event_handlers,
    .on_exit_handlers = easyflip_scene_on_exit_handlers,
    .scene_num = EasyFlipSceneNum,
};
