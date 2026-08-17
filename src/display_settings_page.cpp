#include "display_settings_page.h"

#include <Arduino.h>
#include <Preferences.h>
#include <time.h>

#include "ui/ui.h"
#include "ui/vars.h"

namespace {

constexpr const char *kPrefsNamespace = "hvac_state";
constexpr const char *kPrefsMinPercentKey = "disp_min_pct";
constexpr const char *kPrefsDelayMinKey = "disp_delay_m";
constexpr const char *kPrefsBlackoutEnKey = "disp_bl_en";
constexpr const char *kPrefsBlackoutStartKey = "disp_bl_s";
constexpr const char *kPrefsBlackoutEndKey = "disp_bl_e";

constexpr uint8_t kSliderMax = 98; // entspricht lv_slider_set_range(0, 98) in screens.c
constexpr uint8_t kMinDelayMinutes = 1;
constexpr uint8_t kMaxDelayMinutes = 20;

// Dropdown-Optionen: ganze Stunden 00:00..23:00 (Index 0..23).
constexpr const char *kHourOptions =
    "00:00\n01:00\n02:00\n03:00\n04:00\n05:00\n06:00\n07:00\n08:00\n09:00\n10:00\n11:00\n"
    "12:00\n13:00\n14:00\n15:00\n16:00\n17:00\n18:00\n19:00\n20:00\n21:00\n22:00\n23:00";

uint8_t g_dim_min_percent = 1;
uint8_t g_delay_minutes = 2;
bool g_blackout_enabled = false;
uint8_t g_blackout_start_hour = 22;
uint8_t g_blackout_end_hour = 6;

void save_settings()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, false)) {
        return;
    }
    prefs.putUChar(kPrefsMinPercentKey, g_dim_min_percent);
    prefs.putUChar(kPrefsDelayMinKey, g_delay_minutes);
    prefs.putBool(kPrefsBlackoutEnKey, g_blackout_enabled);
    prefs.putUChar(kPrefsBlackoutStartKey, g_blackout_start_hour);
    prefs.putUChar(kPrefsBlackoutEndKey, g_blackout_end_hour);
    prefs.end();
}

void load_settings()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, true)) {
        return;
    }
    g_dim_min_percent = prefs.getUChar(kPrefsMinPercentKey, g_dim_min_percent);
    g_delay_minutes = prefs.getUChar(kPrefsDelayMinKey, g_delay_minutes);
    g_blackout_enabled = prefs.getBool(kPrefsBlackoutEnKey, g_blackout_enabled);
    g_blackout_start_hour = prefs.getUChar(kPrefsBlackoutStartKey, g_blackout_start_hour);
    g_blackout_end_hour = prefs.getUChar(kPrefsBlackoutEndKey, g_blackout_end_hour);
    prefs.end();

    if (g_dim_min_percent > kSliderMax) {
        g_dim_min_percent = kSliderMax;
    }
    if (g_delay_minutes < kMinDelayMinutes) {
        g_delay_minutes = kMinDelayMinutes;
    }
    if (g_delay_minutes > kMaxDelayMinutes) {
        g_delay_minutes = kMaxDelayMinutes;
    }
    if (g_blackout_start_hour > 23) {
        g_blackout_start_hour = 0;
    }
    if (g_blackout_end_hour > 23) {
        g_blackout_end_hour = 0;
    }
}

void update_minutes_label()
{
    if (objects.minutes_fade_out == nullptr) {
        return;
    }
    char buf[8];
    snprintf(buf, sizeof(buf), "%u", g_delay_minutes);
    lv_label_set_text(objects.minutes_fade_out, buf);
}

void on_slider_changed(lv_event_t *e)
{
    (void)e;
    if (objects.slider_dimmed_substract_value == nullptr) {
        return;
    }
    int32_t value = lv_slider_get_value(objects.slider_dimmed_substract_value);
    if (value < 0) {
        value = 0;
    }
    if (value > kSliderMax) {
        value = kSliderMax;
    }
    g_dim_min_percent = static_cast<uint8_t>(value);
    save_settings();
}

void on_minute_inc(lv_event_t *e)
{
    (void)e;
    if (g_delay_minutes < kMaxDelayMinutes) {
        g_delay_minutes++;
        update_minutes_label();
        save_settings();
    }
}

void on_minute_dec(lv_event_t *e)
{
    (void)e;
    if (g_delay_minutes > kMinDelayMinutes) {
        g_delay_minutes--;
        update_minutes_label();
        save_settings();
    }
}

void on_blackout_enable_changed(lv_event_t *e)
{
    (void)e;
    if (objects.sw_display_turnoff_enable == nullptr) {
        return;
    }
    g_blackout_enabled = lv_obj_has_state(objects.sw_display_turnoff_enable, LV_STATE_CHECKED);
    save_settings();
}

void on_blackout_start_changed(lv_event_t *e)
{
    (void)e;
    if (objects.select_display_turnoff_time_start == nullptr) {
        return;
    }
    g_blackout_start_hour = static_cast<uint8_t>(lv_dropdown_get_selected(objects.select_display_turnoff_time_start));
    save_settings();
}

void on_blackout_end_changed(lv_event_t *e)
{
    (void)e;
    if (objects.select_display_turnoff_time_end == nullptr) {
        return;
    }
    g_blackout_end_hour = static_cast<uint8_t>(lv_dropdown_get_selected(objects.select_display_turnoff_time_end));
    save_settings();
}

} // namespace

void display_settings_page_init()
{
    load_settings();

    if (objects.slider_dimmed_substract_value != nullptr) {
        lv_slider_set_value(objects.slider_dimmed_substract_value, g_dim_min_percent, LV_ANIM_OFF);
        set_var_int_dim_value(g_dim_min_percent); // haelt die generierte tick_screen-Anzeige konsistent
        lv_obj_add_event_cb(objects.slider_dimmed_substract_value, on_slider_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }

    update_minutes_label();
    if (objects.btn_minute_fadeout_inc != nullptr) {
        lv_obj_add_event_cb(objects.btn_minute_fadeout_inc, on_minute_inc, LV_EVENT_CLICKED, nullptr);
    }
    if (objects.btn_minute_fadeout_dec != nullptr) {
        lv_obj_add_event_cb(objects.btn_minute_fadeout_dec, on_minute_dec, LV_EVENT_CLICKED, nullptr);
    }

    if (objects.sw_display_turnoff_enable != nullptr) {
        if (g_blackout_enabled) {
            lv_obj_add_state(objects.sw_display_turnoff_enable, LV_STATE_CHECKED);
        } else {
            lv_obj_clear_state(objects.sw_display_turnoff_enable, LV_STATE_CHECKED);
        }
        lv_obj_add_event_cb(objects.sw_display_turnoff_enable, on_blackout_enable_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }

    if (objects.select_display_turnoff_time_start != nullptr) {
        lv_dropdown_set_options_static(objects.select_display_turnoff_time_start, kHourOptions);
        lv_dropdown_set_selected(objects.select_display_turnoff_time_start, g_blackout_start_hour);
        lv_obj_add_event_cb(objects.select_display_turnoff_time_start, on_blackout_start_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }

    if (objects.select_display_turnoff_time_end != nullptr) {
        lv_dropdown_set_options_static(objects.select_display_turnoff_time_end, kHourOptions);
        lv_dropdown_set_selected(objects.select_display_turnoff_time_end, g_blackout_end_hour);
        lv_obj_add_event_cb(objects.select_display_turnoff_time_end, on_blackout_end_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }
}

uint8_t display_settings_get_dim_min_percent()
{
    return g_dim_min_percent;
}

uint32_t display_settings_get_dim_delay_ms()
{
    return static_cast<uint32_t>(g_delay_minutes) * 60000UL;
}

bool display_settings_is_blackout_active_now()
{
    if (!g_blackout_enabled) {
        return false;
    }
    if (g_blackout_start_hour == g_blackout_end_hour) {
        return false; // leeres Fenster
    }

    time_t now = time(nullptr);
    struct tm timeinfo;
    if (now <= 0 || localtime_r(&now, &timeinfo) == nullptr) {
        return false; // ohne gueltige Zeit keine Zeitfenster-Abschaltung
    }
    if ((timeinfo.tm_year + 1900) < 2020) {
        return false;
    }

    int hour = timeinfo.tm_hour;
    if (g_blackout_start_hour < g_blackout_end_hour) {
        return (hour >= g_blackout_start_hour && hour < g_blackout_end_hour);
    }
    // ueber Mitternacht (z.B. 22:00 bis 06:00)
    return (hour >= g_blackout_start_hour || hour < g_blackout_end_hour);
}
