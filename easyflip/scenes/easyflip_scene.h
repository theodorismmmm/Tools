#pragma once

#include <gui/scene_manager.h>

// Generate scene id and total count
#define ADD_SCENE(prefix, name, id) EasyFlipScene##id,
typedef enum {
#include "easyflip_scene_config.h"
    EasyFlipSceneNum,
} EasyFlipScene;
#undef ADD_SCENE

extern const SceneManagerHandlers easyflip_scene_handlers;

// Generate scene on_enter handlers declaration
#define ADD_SCENE(prefix, name, id) void prefix##_scene_##name##_on_enter(void*);
#include "easyflip_scene_config.h"
#undef ADD_SCENE

// Generate scene on_event handlers declaration
#define ADD_SCENE(prefix, name, id) \
    bool prefix##_scene_##name##_on_event(void* context, SceneManagerEvent event);
#include "easyflip_scene_config.h"
#undef ADD_SCENE

// Generate scene on_exit handlers declaration
#define ADD_SCENE(prefix, name, id) void prefix##_scene_##name##_on_exit(void* context);
#include "easyflip_scene_config.h"
#undef ADD_SCENE
