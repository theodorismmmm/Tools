#include "../easyflip.h"

typedef enum {
    EasyFlipAddonEsp32 = 0,
    EasyFlipAddonNrf24 = 1,
} EasyFlipAddonIndex;

static void easyflip_scene_addons_callback(void* context, uint32_t index) {
    EasyFlipApp* app = context;
    view_dispatcher_send_custom_event(app->view_dispatcher, index);
}

void easyflip_scene_addons_on_enter(void* context) {
    EasyFlipApp* app = context;

    submenu_reset(app->submenu);
    submenu_set_header(app->submenu, "Add-on Hardware");

    bool any = false;

    if(app->settings.esp32_enabled) {
        submenu_add_item(
            app->submenu,
            "ESP32 / Wi-Fi Dev Kit",
            EasyFlipAddonEsp32,
            easyflip_scene_addons_callback,
            app);
        any = true;
    }

    if(app->settings.nrf24_enabled) {
        submenu_add_item(
            app->submenu,
            "NRF24 Module",
            EasyFlipAddonNrf24,
            easyflip_scene_addons_callback,
            app);
        any = true;
    }

    if(!any) {
        // No boards enabled — show a polite widget instead of an empty menu.
        widget_reset(app->widget);
        widget_add_text_scroll_element(
            app->widget,
            0,
            0,
            128,
            64,
            "No add-on boards yet\n"
            "\n"
            "Enable your hardware in\n"
            "Settings:\n"
            "\n"
            "- ESP32 / Dev Kit\n"
            "- NRF24 Module\n"
            "\n"
            "EasyFlip only shows guides\n"
            "for boards you turned On.\n"
            "\n"
            "Press Back, open Settings,\n"
            "then return here.");
        view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewWidget);
        return;
    }

    view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewSubmenu);
}

bool easyflip_scene_addons_on_event(void* context, SceneManagerEvent event) {
    EasyFlipApp* app = context;
    bool consumed = false;

    if(event.type == SceneManagerEventTypeCustom) {
        if(event.event == EasyFlipAddonEsp32) {
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneAddonEsp32);
            consumed = true;
        } else if(event.event == EasyFlipAddonNrf24) {
            scene_manager_next_scene(app->scene_manager, EasyFlipSceneAddonNrf24);
            consumed = true;
        }
    }

    return consumed;
}

void easyflip_scene_addons_on_exit(void* context) {
    EasyFlipApp* app = context;
    submenu_reset(app->submenu);
    widget_reset(app->widget);
}

void easyflip_scene_addon_esp32_on_enter(void* context) {
    EasyFlipApp* app = context;

    if(app->settings.tech_compact) {
        widget_reset(app->widget);
        widget_add_text_scroll_element(
            app->widget,
            0,
            0,
            128,
            64,
            "ESP32 / Dev Kit\n"
            "(safe educational notes)\n"
            "\n"
            "Typical UART wiring:\n"
            "ESP32 TX -> Flipper RX 14\n"
            "ESP32 RX -> Flipper TX 13\n"
            "GND      -> GND 8/11/18\n"
            "3V3 only (not 5V logic)\n"
            "\n"
            "UART: 115200 8N1 common\n"
            "\n"
            "Safe project ideas:\n"
            "- Local Wi-Fi status page\n"
            "  on your own network\n"
            "- ESP-NOW off-grid pings\n"
            "  between your boards\n"
            "- UART serial console\n"
            "  logs / AT\n"
            "\n"
            "Not included (on purpose):\n"
            "deauth, jamming, Evil\n"
            "Portal credential theft.");
    } else {
        widget_reset(app->widget);
        widget_add_text_scroll_element(
            app->widget,
            0,
            0,
            128,
            64,
            "ESP32 / Wi-Fi Dev Kit\n"
            "\n"
            "What you can safely do:\n"
            "learn UART, build a tiny\n"
            "status portal on YOUR Wi-Fi,\n"
            "and try ESP-NOW pings with\n"
            "boards you own — offline\n"
            "and educational.\n"
            "\n"
            "Flipper pin reminders:\n"
            "- Pin 13 = TX (USART1)\n"
            "- Pin 14 = RX (USART1)\n"
            "- Share GND with the ESP\n"
            "- Use 3.3V logic levels\n"
            "\n"
            "Starter ideas:\n"
            "1) Serial console: see ESP\n"
            "   boot logs on Flipper\n"
            "2) Local status portal:\n"
            "   show uptime/RSSI on a\n"
            "   page only you open\n"
            "3) ESP-NOW: send hello\n"
            "   packets between your\n"
            "   own ESP boards\n"
            "\n"
            "EasyFlip will never guide\n"
            "you through Wi-Fi attacks,\n"
            "credential harvesting, or\n"
            "jamming. Keep it kind.");
    }

    view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewWidget);
}

bool easyflip_scene_addon_esp32_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void easyflip_scene_addon_esp32_on_exit(void* context) {
    EasyFlipApp* app = context;
    widget_reset(app->widget);
}

void easyflip_scene_addon_nrf24_on_enter(void* context) {
    EasyFlipApp* app = context;

    if(app->settings.tech_compact) {
        widget_reset(app->widget);
        widget_add_text_scroll_element(
            app->widget,
            0,
            0,
            128,
            64,
            "NRF24 (compact)\n"
            "\n"
            "2.4 GHz SPI radio module\n"
            "for learning links between\n"
            "YOUR devices.\n"
            "\n"
            "Typical SPI ideas:\n"
            "CE / CSN / SCK / MOSI /\n"
            "MISO + 3.3V + GND\n"
            "(follow your module pinout;\n"
            "keep logic at 3.3V).\n"
            "\n"
            "Safe learning topics:\n"
            "- 2.4 GHz channels 0-125\n"
            "- Spectrum / channel map\n"
            "  concepts (busy vs quiet)\n"
            "- Short ACK test between\n"
            "  two of your modules\n"
            "\n"
            "No MouseJack / injection\n"
            "or unauthorized links.");
    } else {
        widget_reset(app->widget);
        widget_add_text_scroll_element(
            app->widget,
            0,
            0,
            128,
            64,
            "NRF24 module guide\n"
            "\n"
            "NRF24 boards are tiny\n"
            "2.4 GHz radios. Great for\n"
            "learning wireless basics\n"
            "with hardware you own.\n"
            "\n"
            "Safe things to explore:\n"
            "- What a channel means in\n"
            "  the 2.4 GHz band\n"
            "- Why some channels look\n"
            "  busier near Wi-Fi\n"
            "- Simple ping/ACK tests\n"
            "  between your modules\n"
            "- SPI wiring discipline\n"
            "  (3.3V, shared GND)\n"
            "\n"
            "GPIO mindset:\n"
            "match your breakout's CE,\n"
            "CSN, SCK, MOSI, MISO to\n"
            "Flipper pins carefully and\n"
            "never feed 5V into GPIO.\n"
            "\n"
            "EasyFlip stays educational:\n"
            "no keystroke injection,\n"
            "no MouseJack playbooks,\n"
            "no attacking strangers.");
    }

    view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewWidget);
}

bool easyflip_scene_addon_nrf24_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void easyflip_scene_addon_nrf24_on_exit(void* context) {
    EasyFlipApp* app = context;
    widget_reset(app->widget);
}
