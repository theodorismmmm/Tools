#include "../easyflip.h"

typedef enum {
    EasyFlipSettingsEsp32,
    EasyFlipSettingsNrf24,
    EasyFlipSettingsWelcome,
    EasyFlipSettingsTech,
} EasyFlipSettingsIndex;

static const char* off_on_text[] = {"Off", "On"};
static const char* tech_text[] = {"Simple", "Compact Tech"};

static void easyflip_settings_esp32_change(VariableItem* item) {
    EasyFlipApp* app = variable_item_get_context(item);
    uint8_t index = variable_item_get_current_value_index(item);
    variable_item_set_current_value_text(item, off_on_text[index]);
    app->settings.esp32_enabled = (index == 1);
}

static void easyflip_settings_nrf24_change(VariableItem* item) {
    EasyFlipApp* app = variable_item_get_context(item);
    uint8_t index = variable_item_get_current_value_index(item);
    variable_item_set_current_value_text(item, off_on_text[index]);
    app->settings.nrf24_enabled = (index == 1);
}

static void easyflip_settings_welcome_change(VariableItem* item) {
    EasyFlipApp* app = variable_item_get_context(item);
    uint8_t index = variable_item_get_current_value_index(item);
    variable_item_set_current_value_text(item, off_on_text[index]);
    app->settings.welcome_enabled = (index == 1);
}

static void easyflip_settings_tech_change(VariableItem* item) {
    EasyFlipApp* app = variable_item_get_context(item);
    uint8_t index = variable_item_get_current_value_index(item);
    variable_item_set_current_value_text(item, tech_text[index]);
    app->settings.tech_compact = (index == 1);
}

void easyflip_scene_settings_on_enter(void* context) {
    EasyFlipApp* app = context;
    VariableItemList* list = app->variable_item_list;
    VariableItem* item;

    variable_item_list_reset(list);

    item = variable_item_list_add(
        list, "ESP32 / Dev Kit", 2, easyflip_settings_esp32_change, app);
    variable_item_set_current_value_index(item, app->settings.esp32_enabled ? 1 : 0);
    variable_item_set_current_value_text(item, off_on_text[app->settings.esp32_enabled ? 1 : 0]);

    item = variable_item_list_add(list, "NRF24 Module", 2, easyflip_settings_nrf24_change, app);
    variable_item_set_current_value_index(item, app->settings.nrf24_enabled ? 1 : 0);
    variable_item_set_current_value_text(item, off_on_text[app->settings.nrf24_enabled ? 1 : 0]);

    item = variable_item_list_add(
        list, "Welcome Screen", 2, easyflip_settings_welcome_change, app);
    variable_item_set_current_value_index(item, app->settings.welcome_enabled ? 1 : 0);
    variable_item_set_current_value_text(
        item, off_on_text[app->settings.welcome_enabled ? 1 : 0]);

    item = variable_item_list_add(list, "Tech Details", 2, easyflip_settings_tech_change, app);
    variable_item_set_current_value_index(item, app->settings.tech_compact ? 1 : 0);
    variable_item_set_current_value_text(item, tech_text[app->settings.tech_compact ? 1 : 0]);

    UNUSED(EasyFlipSettingsEsp32);
    UNUSED(EasyFlipSettingsNrf24);
    UNUSED(EasyFlipSettingsWelcome);
    UNUSED(EasyFlipSettingsTech);

    view_dispatcher_switch_to_view(app->view_dispatcher, EasyFlipViewVariableItemList);
}

bool easyflip_scene_settings_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void easyflip_scene_settings_on_exit(void* context) {
    EasyFlipApp* app = context;
    // Persist best-effort; never crash if SD is missing.
    easyflip_settings_save(&app->settings);
    variable_item_list_reset(app->variable_item_list);
}
