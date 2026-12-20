#include "../easyflip.h"

typedef enum {
    EasyFlipMenuSubGhz,
    EasyFlipMenuInfrared,
    EasyFlipMenuNfc,
    EasyFlipMenuEmergency,
    EasyFlipMenuAddons,
    EasyFlipMenuSettings,
} EasyFlipMenuIndex;

static void easyflip_scene_menu_callback(void* context, uint32_t index) {
    EasyFlipApp* app = context;
    view_dispatcher_send_custom_event(app->view_dispatcher, index);
}

void easyflip_scene_menu_on_enter(void* context) {
    EasyFlipApp* app = context;

    submenu_reset(app->submenu);
    submenu_set_header(app->submenu, "EasyFlip");

    submenu_add_item(
        app->submenu, "Sub-GHz Guide", EasyFlipMenuSubGhz, easyflip_scene_menu_callback, app);
    submenu_add_item(
        app->submenu, "Infrared Guide", EasyFlipMenuInfrared, easyflip_scene_menu_callback, app);
    submenu_add_item(
        app->submenu, "NFC & RFID Guide", EasyFlipMenuNfc, easyflip_scene_menu_callback, app);
    submenu_add_item(
        app->submenu,
        "Emergency & Utilities",
        EasyFlipMenuEmergency,
        easyflip_scene_menu_callback,
        app);
    submenu_add_item(
        app->submenu, "Add-on Hardware", EasyFlipMenuAddons, easyflip_scene_menu_callback, app);
    submenu_add_item(
        app->submenu, "Settings", EasyFlipMenuSettings, easyflip_scene_menu_callback, app);

    view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewSubmenu);
}

bool easyflip_scene_menu_on_event(void* context, SceneManagerEvent event) {
    EasyFlipApp* app = context;
    bool consumed = false;

    if(event.type == SceneManagerEventTypeCustom) {
        switch(event.event) {
        case EasyFlipMenuSubGhz:
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneSubGhz);
            consumed = true;
            break;
        case EasyFlipMenuInfrared:
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneInfrared);
            consumed = true;
            break;
        case EasyFlipMenuNfc:
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneNfc);
            consumed = true;
            break;
        case EasyFlipMenuEmergency:
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneEmergency);
            consumed = true;
            break;
        case EasyFlipMenuAddons:
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneAddons);
            consumed = true;
            break;
        case EasyFlipMenuSettings:
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneSettings);
            consumed = true;
            break;
        default:
            break;
        }
    }

    return consumed;
}

void easyflip_scene_menu_on_exit(void* context) {
    EasyFlipApp* app = context;
    submenu_reset(app->submenu);
}
