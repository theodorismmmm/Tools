#include "../easyflip.h"

void easyflip_scene_morse_on_enter(void* context) {
    EasyFlipApp* app = context;

    widget_reset(app->widget);
    widget_add_text_scroll_element(
        app->widget,
        0,
        0,
        128,
        64,
        "Morse quick reference\n"
        "\n"
        "SOS  ... --- ...\n"
        "\n"
        "A .-    B -...  C -.-.\n"
        "D -..   E .     F ..-.\n"
        "G --.   H ....  I ..\n"
        "J .---  K -.-   L .-..\n"
        "M --    N -.    O ---\n"
        "P .--.  Q --.-  R .-.\n"
        "S ...   T -     U ..-\n"
        "V ...-  W .--   X -..-\n"
        "Y -.--  Z --..\n"
        "\n"
        "0 -----  1 .----\n"
        "2 ..---  3 ...--\n"
        "4 ....-  5 .....\n"
        "6 -....  7 --...\n"
        "8 ---..  9 ----.\n"
        "\n"
        "Tip: short = dot, long = dash.\n"
        "Use Emergency > SOS Beacon\n"
        "to practice safely.");

    view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewWidget);
}

bool easyflip_scene_morse_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void easyflip_scene_morse_on_exit(void* context) {
    EasyFlipApp* app = context;
    widget_reset(app->widget);
}
