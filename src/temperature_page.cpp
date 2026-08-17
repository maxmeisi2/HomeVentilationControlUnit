#include "temperature_page.h"

#include <Preferences.h>

#include "gui_communication.h"
#include "ui/screens.h"

namespace {

TemperaturePageSensorValues g_values = {
    "--.-",
    "--.-",
    "--.-",
    "--.-",
    "--.-",
    "---"
};

uint32_t g_last_update_ms = 0;

constexpr const char *kPrefsNamespace = "hvac_state";
constexpr const char *kPrefsRoomTargetKey = "room_target_x10";

constexpr int16_t kRoomTargetDefaultX10 = 210;
constexpr int16_t kRoomTargetMinX10 = 120;
constexpr int16_t kRoomTargetMaxX10 = 350;
constexpr int16_t kRoomTargetStepX10 = 5;
constexpr uint32_t kRoomTargetSaveDebounceMs = 5000U;
constexpr uint32_t kRoomTargetHoldStartMs = 2000U;
constexpr uint32_t kRoomTargetHoldRepeatMs = 500U;

int16_t g_room_target_x10 = kRoomTargetDefaultX10;
bool g_room_target_dirty = false;
uint32_t g_room_target_last_change_ms = 0;

bool g_room_target_hold_active = false;
int8_t g_room_target_hold_direction = 0;
uint32_t g_room_target_hold_started_ms = 0;
uint32_t g_room_target_hold_next_repeat_ms = 0;
bool g_room_target_hold_did_repeat = false;

int16_t clamp_room_target_x10(int32_t target_x10)
{
    if (target_x10 < kRoomTargetMinX10) {
        return kRoomTargetMinX10;
    }
    if (target_x10 > kRoomTargetMaxX10) {
        return kRoomTargetMaxX10;
    }
    return static_cast<int16_t>(target_x10);
}

String room_target_to_text(int16_t target_x10)
{
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%ld.%ld", static_cast<long>(target_x10 / 10), static_cast<long>(abs(target_x10 % 10)));
    return String(buffer);
}

String format_temperature_text(float value_c)
{
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%.1f", value_c);
    return String(buffer);
}

String format_integer_text(float value)
{
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%ld", static_cast<long>(lroundf(value)));
    return String(buffer);
}

void save_room_target()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, false)) {
        return;
    }

    prefs.putShort(kPrefsRoomTargetKey, g_room_target_x10);
    prefs.end();
}

void load_room_target()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, true)) {
        g_room_target_x10 = kRoomTargetDefaultX10;
        return;
    }

    int16_t loaded = prefs.getShort(kPrefsRoomTargetKey, kRoomTargetDefaultX10);
    prefs.end();

    g_room_target_x10 = clamp_room_target_x10(loaded);
}

void sync_room_target_to_ui()
{
    set_var_txt_room_temp_target(room_target_to_text(g_room_target_x10).c_str());
}

void mark_room_target_dirty()
{
    g_room_target_dirty = true;
    g_room_target_last_change_ms = millis();
}

void on_room_target_button_pressed(lv_event_t *e)
{
    lv_obj_t *target = lv_event_get_current_target(e);
    if (target == nullptr) {
        return;
    }

    int8_t direction = 0;
    if (target == objects.btn_room_temp_target_decrease) {
        direction = -1;
    } else if (target == objects.btn_room_temp_target_increase) {
        direction = 1;
    } else {
        return;
    }

    uint32_t now_ms = millis();
    g_room_target_hold_active = true;
    g_room_target_hold_direction = direction;
    g_room_target_hold_started_ms = now_ms;
    g_room_target_hold_next_repeat_ms = now_ms + kRoomTargetHoldStartMs;
    g_room_target_hold_did_repeat = false;
}

void finish_room_target_button_hold()
{
    if (!g_room_target_hold_active) {
        return;
    }

    if (!g_room_target_hold_did_repeat) {
        temperature_page_adjust_room_target(g_room_target_hold_direction > 0 ? 0.5f : -0.5f);
    }

    g_room_target_hold_active = false;
    g_room_target_hold_direction = 0;
    g_room_target_hold_started_ms = 0;
    g_room_target_hold_next_repeat_ms = 0;
    g_room_target_hold_did_repeat = false;
}

void on_room_target_button_released(lv_event_t *e)
{
    (void)e;
    finish_room_target_button_hold();
}

void register_temperature_page_callbacks()
{
    if (objects.btn_room_temp_target_decrease != nullptr) {
        lv_obj_add_event_cb(objects.btn_room_temp_target_decrease, on_room_target_button_pressed, LV_EVENT_PRESSED, nullptr);
        lv_obj_add_event_cb(objects.btn_room_temp_target_decrease, on_room_target_button_released, LV_EVENT_RELEASED, nullptr);
        lv_obj_add_event_cb(objects.btn_room_temp_target_decrease, on_room_target_button_released, LV_EVENT_PRESS_LOST, nullptr);
    }

    if (objects.btn_room_temp_target_increase != nullptr) {
        lv_obj_add_event_cb(objects.btn_room_temp_target_increase, on_room_target_button_pressed, LV_EVENT_PRESSED, nullptr);
        lv_obj_add_event_cb(objects.btn_room_temp_target_increase, on_room_target_button_released, LV_EVENT_RELEASED, nullptr);
        lv_obj_add_event_cb(objects.btn_room_temp_target_increase, on_room_target_button_released, LV_EVENT_PRESS_LOST, nullptr);
    }
}

} // namespace

void temperature_page_init()
{
    g_last_update_ms = 0;
    g_room_target_dirty = false;
    g_room_target_last_change_ms = 0;
    g_room_target_hold_active = false;
    g_room_target_hold_direction = 0;
    g_room_target_hold_started_ms = 0;
    g_room_target_hold_next_repeat_ms = 0;
    g_room_target_hold_did_repeat = false;
    load_room_target();
    sync_room_target_to_ui();
    register_temperature_page_callbacks();

    g_values.temperature_extract_air = "--.-";
    g_values.temperature_supply_air = "--.-";
    g_values.temperature_exhaust_air = "--.-";
    g_values.temperature_outside_air = "--.-";
    g_values.moisture = "--.-";
    g_values.co2 = "---";
}

void temperature_page_tick(uint32_t now_ms)
{
    if (g_room_target_hold_active && g_room_target_hold_direction != 0) {
        if (now_ms >= g_room_target_hold_next_repeat_ms) {
            temperature_page_adjust_room_target(g_room_target_hold_direction > 0 ? 0.5f : -0.5f);
            g_room_target_hold_did_repeat = true;
            g_room_target_hold_next_repeat_ms = now_ms + kRoomTargetHoldRepeatMs;
        }
    }

    if (g_room_target_dirty && (now_ms - g_room_target_last_change_ms) >= kRoomTargetSaveDebounceMs) {
        save_room_target();
        g_room_target_dirty = false;
    }

    if (g_last_update_ms != 0 && (now_ms - g_last_update_ms) < 1000U) {
        return;
    }

    g_last_update_ms = now_ms;

    // Live values are fed asynchronously via Intercom setter APIs.
}

const TemperaturePageSensorValues &temperature_page_get_values()
{
    return g_values;
}

float temperature_page_get_room_target_c()
{
    return static_cast<float>(g_room_target_x10) / 10.0f;
}

String temperature_page_get_room_target_text()
{
    return room_target_to_text(g_room_target_x10);
}

void temperature_page_adjust_room_target(float delta_c)
{
    int16_t delta_x10 = static_cast<int16_t>(delta_c * 10.0f);
    if (delta_x10 == 0) {
        delta_x10 = delta_c < 0.0f ? -kRoomTargetStepX10 : kRoomTargetStepX10;
    }

    int16_t new_target_x10 = clamp_room_target_x10(static_cast<int32_t>(g_room_target_x10) + delta_x10);
    if (new_target_x10 == g_room_target_x10) {
        return;
    }

    g_room_target_x10 = new_target_x10;
    mark_room_target_dirty();
    sync_room_target_to_ui();
}

void temperature_page_set_room_target_c(float target_c)
{
    int16_t target_x10 = static_cast<int16_t>(target_c * 10.0f);
    int16_t new_target_x10 = clamp_room_target_x10(target_x10);
    if (new_target_x10 == g_room_target_x10) {
        return;
    }

    g_room_target_x10 = new_target_x10;
    mark_room_target_dirty();
    sync_room_target_to_ui();
}

void temperature_page_set_temperature_extract_air_c(float value_c)
{
    g_values.temperature_extract_air = format_temperature_text(value_c);
}

void temperature_page_set_temperature_supply_air_c(float value_c)
{
    g_values.temperature_supply_air = format_temperature_text(value_c);
}

void temperature_page_set_temperature_exhaust_air_c(float value_c)
{
    g_values.temperature_exhaust_air = format_temperature_text(value_c);
}

void temperature_page_set_temperature_outside_air_c(float value_c)
{
    g_values.temperature_outside_air = format_temperature_text(value_c);
}

void temperature_page_set_moisture_percent(float value_percent)
{
    g_values.moisture = format_integer_text(value_percent);
}

void temperature_page_set_co2_ppm(float value_ppm)
{
    g_values.co2 = format_integer_text(value_ppm);
}

void temperature_page_set_temperature_outside_air_invalid()
{
    g_values.temperature_outside_air = "--.-";
}

void temperature_page_set_temperature_supply_air_invalid()
{
    g_values.temperature_supply_air = "--.-";
}

void temperature_page_set_temperature_extract_air_invalid()
{
    g_values.temperature_extract_air = "--.-";
}

void temperature_page_set_temperature_exhaust_air_invalid()
{
    g_values.temperature_exhaust_air = "--.-";
}

void temperature_page_set_moisture_invalid()
{
    g_values.moisture = "--.-";
}

void temperature_page_set_co2_invalid()
{
    g_values.co2 = "---";
}
