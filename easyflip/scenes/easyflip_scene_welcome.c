#include "../easyflip.h"

static void easyflip_scene_welcome_callback(void* context) {
    furi_assert(context);
    EasyFlipApp* app = context;
    view_dispatcher_send_custom_event(app->view_dispatcher, EasyFlipCustomEventPopupDone);
}

void easyflip_scene_welcome_on_enter(void* context) {
    EasyFlipApp* app = context;

    popup_reset(app->popup);
    popup_set_header(app->popup, "Welcome", 64, 18, AlignCenter, AlignBottom);
    popup_set_text(
        app->popup,
        "EasyFlip · Safe Beginner Tools\n\nPress OK to continue",
        64,
        36,
        AlignCenter,
        AlignTop);
    popup_set_context(app->popup, app);
    popup_set_callback(app->popup, easyflip_scene_welcome_callback);
    popup_set_timeout(app->popup, 2500);
    popup_enable_timeout(app->popup);

    view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewPopup);
}

bool easyflip_scene_welcome_on_event(void* context, SceneManagerEvent event) {
    EasyFlipApp* app = context;
    bool consumed = false;

    if(event.type == SceneManagerEventTypeCustom) {
        if(event.event == EasyFlipCustomEventPopupDone) {
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneMenu);
            consumed = true;
        }
    } else if(event.type == SceneManagerEventTypeBack) {
        // Skip welcome and go to dashboard instead of exiting immediately.
        scene_manager_next_scene(app->scene_manager, EasyFlipSceneMenu);
        consumed = true;
    }

    return consumed;
}

void easyflip_scene_welcome_on_exit(void* context) {
    EasyFlipApp* app = context;
    popup_reset(app->popup);
}
