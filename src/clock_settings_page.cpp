#include "clock_settings_page.h"

#include <Preferences.h>
#include <time.h>

#include "ui/ui.h"
#include "wifi_time_manager.h"

namespace {

constexpr const char *kPrefsNamespace = "hvac_state";
constexpr const char *kPrefsUtcIndexKey = "clk_utc_idx";
constexpr const char *kPrefsDstKey = "clk_dst";
constexpr const char *kPrefsManualKey = "clk_manual";

constexpr uint8_t kUtcIndexCount = 27; // Dropdown-Eintraege UTC-12:00 .. UTC+14:00
constexpr uint8_t kDefaultUtcIndex = 13; // UTC+01:00 (Berlin/Paris)
constexpr uint32_t kClockDisplayRefreshMs = 1000;

uint8_t g_utc_index = kDefaultUtcIndex;
bool g_dst_enabled = true;
bool g_manual_mode = false;
uint32_t g_last_display_refresh_ms = 0;

int utc_offset_hours_from_index(uint8_t index)
{
    return static_cast<int>(index) - 12; // Index 0 = UTC-12, Index 26 = UTC+14
}

String build_posix_tz()
{
    // POSIX-TZ-Offsets sind invertiert (West-positiv): UTC+01:00 -> "UTC-1".
    int posix_offset = -utc_offset_hours_from_index(g_utc_index);

    String tz = "UTC";
    tz += String(posix_offset);
    if (g_dst_enabled) {
        tz += "DST,M3.5.0/2,M10.5.0/3"; // EU-Regel: letzter Sonntag Maerz/Oktober
    }
    return tz;
}

void apply_timezone()
{
    wifi_time_manager_apply_timezone(build_posix_tz());
}

void apply_manual_mode_to_ntp()
{
    wifi_time_manager_set_ntp_enabled(!g_manual_mode);
}

void load_settings()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, true)) {
        return;
    }
    g_utc_index = static_cast<uint8_t>(prefs.getUChar(kPrefsUtcIndexKey, kDefaultUtcIndex));
    g_dst_enabled = prefs.getBool(kPrefsDstKey, true);
    g_manual_mode = prefs.getBool(kPrefsManualKey, false);
    prefs.end();

    if (g_utc_index >= kUtcIndexCount) {
        g_utc_index = kDefaultUtcIndex;
    }
}

void save_settings()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, false)) {
        return;
    }
    prefs.putUChar(kPrefsUtcIndexKey, g_utc_index);
    prefs.putBool(kPrefsDstKey, g_dst_enabled);
    prefs.putBool(kPrefsManualKey, g_manual_mode);
    prefs.end();
}

void refresh_time_labels()
{
    time_t now = time(nullptr);
    struct tm timeinfo;
    if (localtime_r(&now, &timeinfo) == nullptr) {
        return;
    }

    char buf[3];
    if (objects.clock_setting_hour != nullptr) {
        snprintf(buf, sizeof(buf), "%02d", timeinfo.tm_hour);
        lv_label_set_text(objects.clock_setting_hour, buf);
    }
    if (objects.clock_setting_minute != nullptr) {
        snprintf(buf, sizeof(buf), "%02d", timeinfo.tm_min);
        lv_label_set_text(objects.clock_setting_minute, buf);
    }
}

void on_hour_inc(lv_event_t *e)
{
    (void)e;
    wifi_time_manager_adjust_system_time_seconds(3600);
    refresh_time_labels();
}

void on_hour_dec(lv_event_t *e)
{
    (void)e;
    wifi_time_manager_adjust_system_time_seconds(-3600);
    refresh_time_labels();
}

void on_minute_inc(lv_event_t *e)
{
    (void)e;
    wifi_time_manager_adjust_system_time_seconds(60);
    refresh_time_labels();
}

void on_minute_dec(lv_event_t *e)
{
    (void)e;
    wifi_time_manager_adjust_system_time_seconds(-60);
    refresh_time_labels();
}

void on_timezone_changed(lv_event_t *e)
{
    (void)e;
    if (objects.timezone_selector == nullptr) {
        return;
    }
    uint16_t selected = lv_dropdown_get_selected(objects.timezone_selector);
    if (selected >= kUtcIndexCount) {
        return;
    }
    g_utc_index = static_cast<uint8_t>(selected);
    apply_timezone();
    save_settings();
    refresh_time_labels();
}

void on_time_source_changed(lv_event_t *e)
{
    (void)e;
    if (objects.sw_time_source == nullptr) {
        return;
    }
    // Switch: aus = "Manuell" (linkes Label), an = "Zeitserver" (rechtes Label).
    g_manual_mode = !lv_obj_has_state(objects.sw_time_source, LV_STATE_CHECKED);
    apply_manual_mode_to_ntp();
    save_settings();
}

void on_dst_changed(lv_event_t *e)
{
    (void)e;
    if (objects.sw_daylight_saving_time == nullptr) {
        return;
    }
    g_dst_enabled = lv_obj_has_state(objects.sw_daylight_saving_time, LV_STATE_CHECKED);
    apply_timezone();
    save_settings();
    refresh_time_labels();
}

} // namespace

void clock_settings_page_init()
{
    load_settings();
    apply_timezone();
    apply_manual_mode_to_ntp();

    if (objects.timezone_selector != nullptr) {
        lv_dropdown_set_selected(objects.timezone_selector, g_utc_index);
        lv_obj_add_event_cb(objects.timezone_selector, on_timezone_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }

    if (objects.sw_time_source != nullptr) {
        if (g_manual_mode) {
            lv_obj_clear_state(objects.sw_time_source, LV_STATE_CHECKED);
        } else {
            lv_obj_add_state(objects.sw_time_source, LV_STATE_CHECKED);
        }
        lv_obj_add_event_cb(objects.sw_time_source, on_time_source_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }

    if (objects.sw_daylight_saving_time != nullptr) {
        if (g_dst_enabled) {
            lv_obj_add_state(objects.sw_daylight_saving_time, LV_STATE_CHECKED);
        } else {
            lv_obj_clear_state(objects.sw_daylight_saving_time, LV_STATE_CHECKED);
        }
        lv_obj_add_event_cb(objects.sw_daylight_saving_time, on_dst_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }

    if (objects.btn_hour_inc != nullptr) {
        lv_obj_add_event_cb(objects.btn_hour_inc, on_hour_inc, LV_EVENT_CLICKED, nullptr);
    }
    if (objects.btn_hour_dec != nullptr) {
        lv_obj_add_event_cb(objects.btn_hour_dec, on_hour_dec, LV_EVENT_CLICKED, nullptr);
    }
    if (objects.btn_minute_inc != nullptr) {
        lv_obj_add_event_cb(objects.btn_minute_inc, on_minute_inc, LV_EVENT_CLICKED, nullptr);
    }
    if (objects.btn_minute_dec != nullptr) {
        lv_obj_add_event_cb(objects.btn_minute_dec, on_minute_dec, LV_EVENT_CLICKED, nullptr);
    }

    refresh_time_labels();
}

void clock_settings_page_tick(uint32_t now_ms)
{
    if ((now_ms - g_last_display_refresh_ms) < kClockDisplayRefreshMs) {
        return;
    }
    g_last_display_refresh_ms = now_ms;
    refresh_time_labels();
}
