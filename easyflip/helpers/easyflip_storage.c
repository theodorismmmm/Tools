#include "easyflip_storage.h"

#include <furi.h>
#include <flipper_format/flipper_format.h>

void easyflip_settings_set_defaults(EasyFlipSettings* settings) {
    furi_assert(settings);
    settings->esp32_enabled = false;
    settings->nrf24_enabled = false;
    settings->welcome_enabled = true;
    settings->tech_compact = false;
}

bool easyflip_settings_load(EasyFlipSettings* settings) {
    furi_assert(settings);
    easyflip_settings_set_defaults(settings);

    Storage* storage = furi_record_open(RECORD_STORAGE);
    FlipperFormat* ff = flipper_format_file_alloc(storage);
    bool ok = false;

    do {
        if(!flipper_format_file_open_existing(ff, EASYFLIP_SETTINGS_PATH)) {
            break;
        }

        FuriString* file_type = furi_string_alloc();
        uint32_t version = 0;
        if(!flipper_format_read_header(ff, file_type, &version)) {
            furi_string_free(file_type);
            break;
        }
        furi_string_free(file_type);

        if(version != EASYFLIP_SETTINGS_VER) {
            break;
        }

        bool esp32 = false;
        bool nrf24 = false;
        bool welcome = true;
        bool tech = false;

        // Missing keys keep defaults — never crash on partial files.
        flipper_format_read_bool(ff, "Esp32", &esp32, 1);
        flipper_format_read_bool(ff, "Nrf24", &nrf24, 1);
        flipper_format_read_bool(ff, "Welcome", &welcome, 1);
        flipper_format_read_bool(ff, "TechCompact", &tech, 1);

        settings->esp32_enabled = esp32;
        settings->nrf24_enabled = nrf24;
        settings->welcome_enabled = welcome;
        settings->tech_compact = tech;
        ok = true;
    } while(false);

    flipper_format_free(ff);
    furi_record_close(RECORD_STORAGE);
    return ok;
}

bool easyflip_settings_save(const EasyFlipSettings* settings) {
    furi_assert(settings);

    Storage* storage = furi_record_open(RECORD_STORAGE);
    FlipperFormat* ff = flipper_format_file_alloc(storage);
    bool ok = false;

    do {
        // Create apps_data/easyflip if needed; ignore failure (no SD / read-only).
        storage_simply_mkdir(storage, EXT_PATH("apps_data"));
        storage_simply_mkdir(storage, EASYFLIP_SETTINGS_DIR);

        if(!flipper_format_file_open_always(ff, EASYFLIP_SETTINGS_PATH)) {
            break;
        }

        if(!flipper_format_write_header_cstr(ff, EASYFLIP_SETTINGS_TYPE, EASYFLIP_SETTINGS_VER)) {
            break;
        }

        if(!flipper_format_write_comment_cstr(ff, "EasyFlip beginner settings — safe defaults")) {
            break;
        }

        bool esp32 = settings->esp32_enabled;
        bool nrf24 = settings->nrf24_enabled;
        bool welcome = settings->welcome_enabled;
        bool tech = settings->tech_compact;

        if(!flipper_format_write_bool(ff, "Esp32", &esp32, 1)) break;
        if(!flipper_format_write_bool(ff, "Nrf24", &nrf24, 1)) break;
        if(!flipper_format_write_bool(ff, "Welcome", &welcome, 1)) break;
        if(!flipper_format_write_bool(ff, "TechCompact", &tech, 1)) break;

        ok = true;
    } while(false);

    flipper_format_free(ff);
    furi_record_close(RECORD_STORAGE);
    return ok;
}
