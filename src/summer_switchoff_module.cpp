#include "summer_switchoff_module.h"

#include <Preferences.h>

#include "log_page.h"
#include "modbus_server_module.h"
#include "temperature_page.h"
#include "ui/screens.h"

namespace {

constexpr const char *kPrefsNamespace = "hvac_state";
constexpr const char *kPrefsEnabledKey = "sum_off_en";

// Hysterese: Pause endet erst, wenn die externe Aussenluft den Sollwert um diesen Betrag unterschreitet.
constexpr float kHysteresisC = 1.0f;

bool g_enabled = false;
bool g_pause_active = false;

void save_settings()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, false)) {
        return;
    }
    prefs.putBool(kPrefsEnabledKey, g_enabled);
    prefs.end();
}

void load_settings()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, true)) {
        return;
    }
    g_enabled = prefs.getBool(kPrefsEnabledKey, g_enabled);
    prefs.end();
}

void set_indicator(bool active)
{
    if (objects.indicator_heat == nullptr) {
        return;
    }
    if (active) {
        lv_obj_clear_state(objects.indicator_heat, LV_STATE_DISABLED);
    } else {
        lv_obj_add_state(objects.indicator_heat, LV_STATE_DISABLED);
    }
}

void on_switch_changed(lv_event_t *e)
{
    (void)e;
    if (objects.sw_activate_summer_switchoff == nullptr) {
        return;
    }
    g_enabled = lv_obj_has_state(objects.sw_activate_summer_switchoff, LV_STATE_CHECKED);
    save_settings();
    log_page_add(g_enabled ? "Sommer-Abschaltung aktiviert." : "Sommer-Abschaltung deaktiviert.");
}

} // namespace

void summer_switchoff_module_init()
{
    load_settings();

    if (objects.sw_activate_summer_switchoff != nullptr) {
        if (g_enabled) {
            lv_obj_add_state(objects.sw_activate_summer_switchoff, LV_STATE_CHECKED);
        } else {
            lv_obj_clear_state(objects.sw_activate_summer_switchoff, LV_STATE_CHECKED);
        }
        lv_obj_add_event_cb(objects.sw_activate_summer_switchoff, on_switch_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }

    set_indicator(false);
}

bool summer_switchoff_is_pause_active()
{
    float ext_outside_c = 0.0f;
    bool ext_valid = g_enabled && modbus_server_module_get_ext_outside_temp_c(ext_outside_c);
    float target_c = temperature_page_get_room_target_c();

    bool active = g_pause_active;
    if (!ext_valid) {
        active = false; // Schalter aus oder kein gueltiger externer Wert
    } else if (!g_pause_active) {
        if (ext_outside_c > target_c) {
            active = true; // einschalten: Aussenluft ueber Sollwert
        }
    } else {
        if (ext_outside_c <= target_c - kHysteresisC) {
            active = false; // ausschalten mit Hysterese
        }
    }

    if (active != g_pause_active) {
        g_pause_active = active;
        log_page_add(active
            ? "Temperaturpause aktiv: Lueftung aus (Aussenluft > Sollwert)."
            : "Temperaturpause beendet.");
    }

    // Bei aktiver Pause (indicator_heat) Aussenluft-Anzeige aus dem externen Sensor speisen.
    if (active) {
        temperature_page_set_temperature_outside_air_c(ext_outside_c);
    }

    set_indicator(active);
    return active;
}

bool summer_switchoff_indicator_is_active()
{
    return g_pause_active;
}
