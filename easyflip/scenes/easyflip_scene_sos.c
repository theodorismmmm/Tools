#include "../easyflip.h"

// Morse SOS: ... --- ...
// Pattern values: 0 = silence for 1 unit, 1 = dot, 3 = dash.
static const uint8_t sos_pattern[] = {
    1,
    0,
    1,
    0,
    1,
    0,
    0,
    3,
    0,
    3,
    0,
    3,
    0,
    0,
    1,
    0,
    1,
    0,
    1,
    0,
    0,
    0,
    0,
};

#define SOS_PATTERN_LEN  (sizeof(sos_pattern) / sizeof(sos_pattern[0]))
#define SOS_UNIT_MS      120
#define SOS_FREQUENCY_HZ 880.0f
#define SOS_VOLUME       0.8f

static void easyflip_sos_ui_refresh(EasyFlipApp* app);

static void easyflip_sos_speaker_off(EasyFlipApp* app) {
    if(app->sos_tone_on && furi_hal_speaker_is_mine()) {
        furi_hal_speaker_stop();
        app->sos_tone_on = false;
    }
}

static void easyflip_sos_speaker_release(EasyFlipApp* app) {
    easyflip_sos_speaker_off(app);
    if(app->sos_speaker_held && furi_hal_speaker_is_mine()) {
        furi_hal_speaker_release();
    }
    app->sos_speaker_held = false;
}

void easyflip_sos_stop(EasyFlipApp* app) {
    furi_assert(app);

    if(app->sos_timer) {
        furi_timer_stop(app->sos_timer);
    }

    app->sos_active = false;
    app->sos_step = 0;
    easyflip_sos_speaker_release(app);

    if(app->notifications) {
        notification_message(app->notifications, &sequence_blink_stop);
        notification_message(app->notifications, &sequence_reset_red);
        notification_message(app->notifications, &sequence_reset_sound);
    }
}

static void easyflip_sos_timer_callback(void* context) {
    EasyFlipApp* app = context;
    if(!app || !app->sos_active) {
        return;
    }

    uint8_t units = sos_pattern[app->sos_step % SOS_PATTERN_LEN];
    app->sos_step = (app->sos_step + 1) % SOS_PATTERN_LEN;

    if(units == 0) {
        easyflip_sos_speaker_off(app);
        notification_message(app->notifications, &sequence_reset_red);
        furi_timer_start(app->sos_timer, SOS_UNIT_MS);
        return;
    }

    if(!app->sos_speaker_held) {
        if(furi_hal_speaker_acquire(50)) {
            app->sos_speaker_held = true;
        }
    }

    if(app->sos_speaker_held && furi_hal_speaker_is_mine()) {
        furi_hal_speaker_start(SOS_FREQUENCY_HZ, SOS_VOLUME);
        app->sos_tone_on = true;
    }

    notification_message(app->notifications, &sequence_set_only_red_255);
    furi_timer_start(app->sos_timer, (uint32_t)units * SOS_UNIT_MS);
}

static void easyflip_sos_start(EasyFlipApp* app) {
    easyflip_sos_stop(app);

    app->sos_active = true;
    app->sos_step = 0;

    if(!app->sos_timer) {
        app->sos_timer = furi_timer_alloc(easyflip_sos_timer_callback, FuriTimerTypeOnce, app);
    }

    notification_message(app->notifications, &sequence_display_backlight_on);
    easyflip_sos_timer_callback(app);
}

static void easyflip_sos_button_callback(GuiButtonType result, InputType type, void* context) {
    EasyFlipApp* app = context;
    if(type != InputTypeShort) {
        return;
    }

    if(result == GuiButtonTypeCenter || result == GuiButtonTypeRight) {
        view_dispatcher_send_custom_event(app->view_dispatcher, EasyFlipCustomEventSosToggle);
    }
}

static void easyflip_sos_ui_refresh(EasyFlipApp* app) {
    widget_reset(app->widget);

    widget_add_string_element(
        app->widget, 64, 8, AlignCenter, AlignCenter, FontPrimary, "SOS Beacon");

    if(app->sos_active) {
        widget_add_string_multiline_element(
            app->widget,
            64,
            28,
            AlignCenter,
            AlignCenter,
            FontSecondary,
            "... --- ...\nRUNNING");
        widget_add_button_element(
            app->widget, GuiButtonTypeCenter, "Stop", easyflip_sos_button_callback, app);
    } else {
        widget_add_string_multiline_element(
            app->widget,
            64,
            28,
            AlignCenter,
            AlignCenter,
            FontSecondary,
            "Safe Morse SOS\nLED + speaker");
        widget_add_button_element(
            app->widget, GuiButtonTypeCenter, "Start", easyflip_sos_button_callback, app);
    }
}

void easyflip_scene_sos_on_enter(void* context) {
    EasyFlipApp* app = context;

    app->sos_active = false;
    app->sos_step = 0;
    app->sos_tone_on = false;
    app->sos_speaker_held = false;

    easyflip_sos_ui_refresh(app);
    view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewWidget);
}

bool easyflip_scene_sos_on_event(void* context, SceneManagerEvent event) {
    EasyFlipApp* app = context;
    bool consumed = false;

    if(event.type == SceneManagerEventTypeCustom) {
        if(event.event == EasyFlipCustomEventSosToggle) {
            if(app->sos_active) {
                easyflip_sos_stop(app);
            } else {
                easyflip_sos_start(app);
            }
            easyflip_sos_ui_refresh(app);
            consumed = true;
        }
    } else if(event.type == SceneManagerEventTypeBack) {
        easyflip_sos_stop(app);
        consumed = false;
    }

    return consumed;
}

void easyflip_scene_sos_on_exit(void* context) {
    EasyFlipApp* app = context;
    easyflip_sos_stop(app);
    widget_reset(app->widget);
}
