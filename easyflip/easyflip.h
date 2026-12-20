#pragma once

#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <gui/modules/submenu.h>
#include <gui/modules/widget.h>
#include <gui/modules/popup.h>
#include <gui/modules/variable_item_list.h>
#include <notification/notification_messages.h>
#include <storage/storage.h>
#include <flipper_format/flipper_format.h>
#include <string.h>

#include "helpers/easyflip_storage.h"
#include "scenes/easyflip_scene.h"

#define EASYFLIP_APP_NAME "EasyFlip"

typedef enum {
    EasyFlipViewSubmenu,
    EasyFlipViewWidget,
    EasyFlipViewPopup,
    EasyFlipViewVariableItemList,
} EasyFlipView;

typedef enum {
    EasyFlipCustomEventPopupDone = 100,
    EasyFlipCustomEventSosToggle,
} EasyFlipCustomEvent;

typedef struct EasyFlipApp {
    Gui* gui;
    NotificationApp* notifications;
    ViewDispatcher* view_dispatcher;
    SceneManager* scene_manager;

    Submenu* submenu;
    Widget* widget;
    Popup* popup;
    VariableItemList* variable_item_list;

    EasyFlipSettings settings;

    // SOS beacon state
    FuriTimer* sos_timer;
    bool sos_active;
    bool sos_speaker_held;
    uint8_t sos_step;
    bool sos_tone_on;
} EasyFlipApp;

void easyflip_sos_stop(EasyFlipApp* app);
