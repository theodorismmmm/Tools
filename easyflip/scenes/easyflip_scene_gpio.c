#include "../easyflip.h"

void easyflip_scene_gpio_on_enter(void* context) {
    EasyFlipApp* app = context;

    if(app->settings.tech_compact) {
        widget_reset(app->widget);
        widget_add_text_scroll_element(
            app->widget,
            0,
            0,
            128,
            64,
            "GPIO pinout (compact)\n"
            "\n"
            "Flipper GPIO is 3.3V ONLY.\n"
            "Never apply 5V.\n"
            "\n"
            "Left (ext) pins:\n"
            "1  5V (power out)\n"
            "2  A7\n"
            "3  A6\n"
            "4  A4\n"
            "5  B3\n"
            "6  B2\n"
            "7  C3\n"
            "8 GND\n"
            "\n"
            "Right pins:\n"
            "9  3.3V\n"
            "10 SWC\n"
            "11 GND\n"
            "12 SWD\n"
            "13 TX / USART1\n"
            "14 RX / USART1\n"
            "15 C1\n"
            "16 C0\n"
            "17 1-Wire / iButton\n"
            "18 GND\n"
            "\n"
            "Safety:\n"
            "- 3.3V logic max\n"
            "- common GND first\n"
            "- series resistors help\n"
            "- unplug before wiring");
    } else {
        widget_reset(app->widget);
        widget_add_text_scroll_element(
            app->widget,
            0,
            0,
            128,
            64,
            "GPIO 3.3V safety guide\n"
            "\n"
            "WARNING: GPIO pins are\n"
            "3.3V logic. 5V can fry\n"
            "your Flipper.\n"
            "\n"
            "External pin numbers\n"
            "(GPIO header):\n"
            "\n"
            "1  = 5V output (power)\n"
            "2  = PA7\n"
            "3  = PA6\n"
            "4  = PA4\n"
            "5  = PB3\n"
            "6  = PB2\n"
            "7  = PC3\n"
            "8  = GND\n"
            "9  = 3.3V\n"
            "10 = SWC (debug)\n"
            "11 = GND\n"
            "12 = SWD (debug)\n"
            "13 = TX (USART1)\n"
            "14 = RX (USART1)\n"
            "15 = PC1\n"
            "16 = PC0\n"
            "17 = 1-Wire\n"
            "18 = GND\n"
            "\n"
            "Beginner rules:\n"
            "1) Power off / unplug USB\n"
            "   before changing wires\n"
            "2) Connect GND first\n"
            "3) Use 3.3V devices only\n"
            "4) Double-check 5V pin\n"
            "   (pin 1) — power, not\n"
            "   a logic input\n"
            "5) Start with blink / UART\n"
            "   tutorials before SPI");
    }

    view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewWidget);
}

bool easyflip_scene_gpio_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void easyflip_scene_gpio_on_exit(void* context) {
    EasyFlipApp* app = context;
    widget_reset(app->widget);
}
