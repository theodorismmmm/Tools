#pragma once

#include <stdbool.h>
#include <storage/storage.h>

typedef struct {
    bool esp32_enabled;
    bool nrf24_enabled;
    bool welcome_enabled;
    bool tech_compact; // false = Simple, true = Compact Tech
} EasyFlipSettings;

#define EASYFLIP_SETTINGS_DIR  EXT_PATH("apps_data/easyflip")
#define EASYFLIP_SETTINGS_PATH EXT_PATH("apps_data/easyflip/settings.cfg")
#define EASYFLIP_SETTINGS_TYPE "EasyFlip Settings"
#define EASYFLIP_SETTINGS_VER  1

void easyflip_settings_set_defaults(EasyFlipSettings* settings);
bool easyflip_settings_load(EasyFlipSettings* settings);
bool easyflip_settings_save(const EasyFlipSettings* settings);
