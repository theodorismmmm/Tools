#include "../easyflip.h"

static void easyflip_widget_show_text(EasyFlipApp* app, const char* text) {
    widget_reset(app->widget);
    widget_add_text_scroll_element(app->widget, 0, 0, 128, 64, text);
    view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewWidget);
}

void easyflip_scene_subghz_on_enter(void* context) {
    EasyFlipApp* app = context;

    if(app->settings.tech_compact) {
        easyflip_widget_show_text(
            app,
            "Sub-GHz (compact)\n"
            "\n"
            "Legal ISM bands (examples):\n"
            "EU: 433.92 / 868.35 MHz\n"
            "US: 315 / 915 MHz\n"
            "\n"
            "Common devices:\n"
            "- Weather stations\n"
            "- TPMS tire sensors\n"
            "- Smart-home remotes\n"
            "\n"
            "Freq = radio channel\n"
            "Modulation = how bits\n"
            "ride on the carrier\n"
            "(AM/OOK, FM/FSK).\n"
            "\n"
            "EasyFlip tip: read only,\n"
            "learn signals you own,\n"
            "follow local radio law.\n"
            "No jamming / attacks.");
    } else {
        easyflip_widget_show_text(
            app,
            "Sub-GHz beginner guide\n"
            "\n"
            "Your Flipper can listen to\n"
            "short-range radio used by\n"
            "many household gadgets.\n"
            "\n"
            "Common legal ISM bands:\n"
            "- EU: 433.92 MHz and\n"
            "  868.35 MHz\n"
            "- US: 315 MHz and\n"
            "  915 MHz\n"
            "\n"
            "What people use them for:\n"
            "- Weather stations\n"
            "- Tire sensors (TPMS)\n"
            "- Door / remote buttons\n"
            "  for gadgets you own\n"
            "\n"
            "Frequency = which radio\n"
            "\"channel\" a device uses.\n"
            "\n"
            "Modulation = the pattern\n"
            "used to encode 1s and 0s\n"
            "on that channel.\n"
            "\n"
            "Stay safe & legal:\n"
            "study your own devices,\n"
            "prefer receive/learn mode,\n"
            "and never jam or attack\n"
            "other people's radios.");
    }
}

bool easyflip_scene_subghz_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void easyflip_scene_subghz_on_exit(void* context) {
    EasyFlipApp* app = context;
    widget_reset(app->widget);
}

void easyflip_scene_infrared_on_enter(void* context) {
    EasyFlipApp* app = context;

    if(app->settings.tech_compact) {
        easyflip_widget_show_text(
            app,
            "Infrared (compact)\n"
            "\n"
            "IR remotes: TV / AC / LED\n"
            "use short light bursts\n"
            "(not radio).\n"
            "\n"
            "Protocols you may see:\n"
            "- NEC (very common)\n"
            "- Samsung\n"
            "- Sony SIRC\n"
            "- RC5 / RC6\n"
            "\n"
            "Safe workflow:\n"
            "1) Point remote at Flipper\n"
            "2) Learn / save buttons\n"
            "3) Name & organize files\n"
            "4) Replay only your gear\n"
            "\n"
            "Bright sun can interfere.");
    } else {
        easyflip_widget_show_text(
            app,
            "Infrared beginner guide\n"
            "\n"
            "IR remotes talk with\n"
            "invisible light pulses.\n"
            "TVs, ACs, and LED strips\n"
            "often use IR.\n"
            "\n"
            "Popular protocols:\n"
            "- NEC — common & simple\n"
            "- Samsung — TV family\n"
            "- Sony — often SIRC\n"
            "- RC5 — older Philips\n"
            "\n"
            "Safe way to learn:\n"
            "1. Hold your remote close\n"
            "2. Capture each button\n"
            "3. Save with clear names\n"
            "4. Keep folders tidy\n"
            "   (LivingRoom/TV/...)\n"
            "\n"
            "Only control devices you\n"
            "own. IR is line-of-sight\n"
            "and usually short range.");
    }
}

bool easyflip_scene_infrared_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void easyflip_scene_infrared_on_exit(void* context) {
    EasyFlipApp* app = context;
    widget_reset(app->widget);
}

void easyflip_scene_nfc_on_enter(void* context) {
    EasyFlipApp* app = context;

    if(app->settings.tech_compact) {
        easyflip_widget_show_text(
            app,
            "NFC & RFID (compact)\n"
            "\n"
            "NFC: 13.56 MHz\n"
            "  phones, NDEF tags,\n"
            "  many access cards\n"
            "\n"
            "LF RFID: 125 kHz\n"
            "  older fobs / badges\n"
            "\n"
            "NDEF payload ideas:\n"
            "- URL\n"
            "- Wi-Fi join hint\n"
            "- Contact (vCard)\n"
            "\n"
            "Safe basics:\n"
            "inspect tags you own,\n"
            "read before write,\n"
            "never clone credentials\n"
            "you are not allowed to.");
    } else {
        easyflip_widget_show_text(
            app,
            "NFC & RFID guide\n"
            "\n"
            "Two different worlds:\n"
            "\n"
            "NFC — 13.56 MHz\n"
            "Used by phones, smart\n"
            "posters, and many modern\n"
            "tags. Can carry NDEF data\n"
            "like a URL, Wi-Fi hint,\n"
            "or contact card.\n"
            "\n"
            "LF RFID — 125 kHz\n"
            "Older key fobs and some\n"
            "building badges. Usually\n"
            "simpler ID numbers, not\n"
            "rich NDEF messages.\n"
            "\n"
            "Beginner-safe habits:\n"
            "- Read tags you own\n"
            "- Look before you write\n"
            "- Keep personal tags\n"
            "  labeled and backed up\n"
            "- Do not copy access\n"
            "  cards without clear\n"
            "  permission");
    }
}

bool easyflip_scene_nfc_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void easyflip_scene_nfc_on_exit(void* context) {
    EasyFlipApp* app = context;
    widget_reset(app->widget);
}
