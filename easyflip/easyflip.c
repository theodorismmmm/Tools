#include "easyflip.h"

static bool easyflip_custom_event_callback(void* context, uint32_t event) {
    furi_assert(context);
    EasyFlipApp* app = context;
    return scene_manager_handle_custom_event(app->scene_manager, event);
}

static bool easyflip_back_event_callback(void* context) {
    furi_assert(context);
    EasyFlipApp* app = context;
    return scene_manager_handle_back_event(app->scene_manager);
}

static EasyFlipApp* easyflip_app_alloc(void) {
    EasyFlipApp* app = malloc(sizeof(EasyFlipApp));
    furi_check(app);

    memset(app, 0, sizeof(EasyFlipApp));

    easyflip_settings_load(&app->settings);

    app->gui = furi_record_open(RECORD_GUI);
    app->notifications = furi_record_open(RECORD_NOTIFICATION);

    app->view_dispatcher = view_dispatcher_alloc();
    app->scene_manager = scene_manager_alloc(&easyflip_scene_handlers, app);

    view_dispatcher_set_event_callback_context(app->view_dispatcher, app);
    view_dispatcher_set_custom_event_callback(app->view_dispatcher, easyflip_custom_event_callback);
    view_dispatcher_set_navigation_event_callback(
        app->view_dispatcher, easyflip_back_event_callback);

    app->submenu = submenu_alloc();
    view_dispatcher_add_view(
        app->view_dispatcher, EasyFlipViewSubmenu, submenu_get_view(app->submenu));

    app->widget = widget_alloc();
    view_dispatcher_add_view(
        app->view_dispatcher, EasyFlipViewWidget, widget_get_view(app->widget));

    app->popup = popup_alloc();
    view_dispatcher_add_view(app->view_dispatcher, EasyFlipViewPopup, popup_get_view(app->popup));

    app->variable_item_list = variable_item_list_alloc();
    view_dispatcher_add_view(
        app->view_dispatcher,
        EasyFlipViewVariableItemList,
        variable_item_list_get_view(app->variable_item_list));

    return app;
}

static void easyflip_app_free(EasyFlipApp* app) {
    furi_assert(app);

    easyflip_sos_stop(app);
    if(app->sos_timer) {
        furi_timer_free(app->sos_timer);
        app->sos_timer = NULL;
    }

    view_dispatcher_remove_view(app->view_dispatcher, EasyFlipViewSubmenu);
    view_dispatcher_remove_view(app->view_dispatcher, EasyFlipViewWidget);
    view_dispatcher_remove_view(app->view_dispatcher, EasyFlipViewPopup);
    view_dispatcher_remove_view(app->view_dispatcher, EasyFlipViewVariableItemList);

    submenu_free(app->submenu);
    widget_free(app->widget);
    popup_free(app->popup);
    variable_item_list_free(app->variable_item_list);

    scene_manager_free(app->scene_manager);
    view_dispatcher_free(app->view_dispatcher);

    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    app->gui = NULL;
    app->notifications = NULL;

    free(app);
}

int32_t easyflip_app(void* p) {
    UNUSED(p);

    EasyFlipApp* app = easyflip_app_alloc();

    view_dispatcher_attach_to_gui(app->view_dispatcher, app->gui, ViewDispatcherTypeFullscreen);

    if(app->settings.welcome_enabled) {
        scene_manager_next_scene(app->scene_manager, EasyFlipSceneWelcome);
    } else {
        scene_manager_next_scene(app->scene_manager, EasyFlipSceneMenu);
    }

    view_dispatcher_run(app->view_dispatcher);

    easyflip_app_free(app);
    return 0;
}
