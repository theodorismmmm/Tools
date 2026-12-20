#include "../easyflip.h"

typedef enum {
    EasyFlipEmergencySos,
    EasyFlipEmergencyMorse,
    EasyFlipEmergencyGpio,
} EasyFlipEmergencyIndex;

static void easyflip_scene_emergency_callback(void* context, uint32_t index) {
    EasyFlipApp* app = context;
    view_dispatcher_send_custom_event(app->view_dispatcher, index);
}

void easyflip_scene_emergency_on_enter(void* context) {
    EasyFlipApp* app = context;

    submenu_reset(app->submenu);
    submenu_set_header(app->submenu, "Emergency & Utils");

    submenu_add_item(
        app->submenu,
        "SOS Buzzer & LED",
        EasyFlipEmergencySos,
        easyflip_scene_emergency_callback,
        app);
    submenu_add_item(
        app->submenu,
        "Morse Quick Reference",
        EasyFlipEmergencyMorse,
        easyflip_scene_emergency_callback,
        app);
    submenu_add_item(
        app->submenu,
        "GPIO 3.3V Safety",
        EasyFlipEmergencyGpio,
        easyflip_scene_emergency_callback,
        app);

    view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewSubmenu);
}

bool easyflip_scene_emergency_on_event(void* context, SceneManagerEvent event) {
    EasyFlipApp* app = context;
    bool consumed = false;

    if(event.type == SceneManagerEventTypeCustom) {
        switch(event.event) {
        case EasyFlipEmergencySos:
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneSos);
            consumed = true;
            break;
        case EasyFlipEmergencyMorse:
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneMorse);
            consumed = true;
            break;
        case EasyFlipEmergencyGpio:
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneGpio);
            consumed = true;
            break;
        default:
            break;
        }
    }

    return consumed;
}

void easyflip_scene_emergency_on_exit(void* context) {
    EasyFlipApp* app = context;
    submenu_reset(app->submenu);
}
