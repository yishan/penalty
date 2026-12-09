#include "penalty_preferences.h"

penalty_language_t penalty_preferences_decode_language(uint8_t value) {
    return value < PENALTY_LANGUAGE_COUNT
        ? (penalty_language_t)value : PENALTY_DEFAULT_LANGUAGE;
}

uint8_t penalty_preferences_encode_language(penalty_language_t language) {
    return (unsigned)language < PENALTY_LANGUAGE_COUNT
        ? (uint8_t)language : (uint8_t)PENALTY_DEFAULT_LANGUAGE;
}

penalty_difficulty_t penalty_preferences_decode_difficulty(uint8_t value) {
    return value <= PENALTY_HARD ? (penalty_difficulty_t)value : PENALTY_NORMAL;
}

uint8_t penalty_preferences_encode_difficulty(penalty_difficulty_t difficulty) {
    return (unsigned)difficulty <= PENALTY_HARD
        ? (uint8_t)difficulty : (uint8_t)PENALTY_NORMAL;
}

bool penalty_preferences_decode_muted(uint8_t value) {
    return value == 1;
}

uint8_t penalty_preferences_encode_muted(bool muted) {
    return muted ? 1u : 0u;
}

#ifdef ESP_PLATFORM
#include "nvs.h"
#include "nvs_flash.h"

static bool s_nvs_ready;

static esp_err_t load_u8(const char *key, uint8_t *out) {
    if (!s_nvs_ready) return ESP_ERR_INVALID_STATE;
    nvs_handle_t handle = 0;
    esp_err_t err = nvs_open("penalty", NVS_READONLY, &handle);
    if (err != ESP_OK) return err;
    err = nvs_get_u8(handle, key, out);
    nvs_close(handle);
    return err;
}

static esp_err_t save_u8(const char *key, uint8_t value) {
    if (!s_nvs_ready) return ESP_ERR_INVALID_STATE;
    nvs_handle_t handle = 0;
    esp_err_t err = nvs_open("penalty", NVS_READWRITE, &handle);
    if (err == ESP_OK) err = nvs_set_u8(handle, key, value);
    if (err == ESP_OK) err = nvs_commit(handle);
    if (handle) nvs_close(handle);
    return err;
}

esp_err_t penalty_preferences_init(void) {
    if (s_nvs_ready) return ESP_OK;
    esp_err_t err = nvs_flash_init();
    if (err == ESP_OK) s_nvs_ready = true;
    return err;
}

penalty_language_t penalty_preferences_load_language(void) {
    uint8_t value = PENALTY_DEFAULT_LANGUAGE;
    return load_u8("language", &value) == ESP_OK
        ? penalty_preferences_decode_language(value) : PENALTY_DEFAULT_LANGUAGE;
}

esp_err_t penalty_preferences_save_language(penalty_language_t language) {
    return save_u8("language", penalty_preferences_encode_language(language));
}

penalty_difficulty_t penalty_preferences_load_difficulty(void) {
    uint8_t value = PENALTY_NORMAL;
    return load_u8("difficulty", &value) == ESP_OK
        ? penalty_preferences_decode_difficulty(value) : PENALTY_NORMAL;
}

esp_err_t penalty_preferences_save_difficulty(penalty_difficulty_t difficulty) {
    return save_u8("difficulty", penalty_preferences_encode_difficulty(difficulty));
}

bool penalty_preferences_load_muted(void) {
    uint8_t value = 0;
    return load_u8("muted", &value) == ESP_OK
        ? penalty_preferences_decode_muted(value) : false;
}

esp_err_t penalty_preferences_save_muted(bool muted) {
    return save_u8("muted", penalty_preferences_encode_muted(muted));
}
#endif
