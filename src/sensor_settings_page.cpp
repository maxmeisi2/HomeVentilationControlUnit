#include "sensor_settings_page.h"

#include <Preferences.h>

#include "ui/screens.h"
#include "temperature_page.h"
#include "log_page.h"

namespace {

constexpr const char *kPrefsNamespace = "hvac_state";
constexpr const char *kPrefsTempSupplyKey = "sens_t_sup";
constexpr const char *kPrefsHumidityKey = "sens_hum";
constexpr const char *kPrefsCo2Key = "sens_co2";

// Standard: Sensoren gelten als verbaut, damit bestehende Geraete unveraendert laufen.
bool g_temp_supply_present = true;
bool g_humidity_present = true;
bool g_co2_present = true;

void save_settings()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, false)) {
        return;
    }
    prefs.putBool(kPrefsTempSupplyKey, g_temp_supply_present);
    prefs.putBool(kPrefsHumidityKey, g_humidity_present);
    prefs.putBool(kPrefsCo2Key, g_co2_present);
    prefs.end();
}

void load_settings()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, true)) {
        return;
    }
    g_temp_supply_present = prefs.getBool(kPrefsTempSupplyKey, g_temp_supply_present);
    g_humidity_present = prefs.getBool(kPrefsHumidityKey, g_humidity_present);
    g_co2_present = prefs.getBool(kPrefsCo2Key, g_co2_present);
    prefs.end();
}

void apply_switch_state(lv_obj_t *sw, bool present)
{
    if (sw == nullptr) {
        return;
    }
    if (present) {
        lv_obj_add_state(sw, LV_STATE_CHECKED);
    } else {
        lv_obj_clear_state(sw, LV_STATE_CHECKED);
    }
}

void on_temp_supply_changed(lv_event_t *e)
{
    (void)e;
    if (objects.sw_sensor_available_temperature_supply_air == nullptr) {
        return;
    }
    g_temp_supply_present = lv_obj_has_state(objects.sw_sensor_available_temperature_supply_air, LV_STATE_CHECKED);
    if (!g_temp_supply_present) {
        temperature_page_set_temperature_supply_air_invalid();
    }
    save_settings();
    log_page_add(g_temp_supply_present ? "Sensor Zuluft-Temperatur aktiviert" : "Sensor Zuluft-Temperatur deaktiviert");
}

void on_humidity_changed(lv_event_t *e)
{
    (void)e;
    if (objects.sw_sensor_available_humidity == nullptr) {
        return;
    }
    g_humidity_present = lv_obj_has_state(objects.sw_sensor_available_humidity, LV_STATE_CHECKED);
    if (!g_humidity_present) {
        temperature_page_set_moisture_invalid();
    }
    save_settings();
    log_page_add(g_humidity_present ? "Feuchtigkeitssensor aktiviert" : "Feuchtigkeitssensor deaktiviert");
}

void on_co2_changed(lv_event_t *e)
{
    (void)e;
    if (objects.sw_sensor_available_co2 == nullptr) {
        return;
    }
    g_co2_present = lv_obj_has_state(objects.sw_sensor_available_co2, LV_STATE_CHECKED);
    if (!g_co2_present) {
        temperature_page_set_co2_invalid();
    }
    save_settings();
    log_page_add(g_co2_present ? "CO2-Sensor aktiviert" : "CO2-Sensor deaktiviert");
}

} // namespace

void sensor_settings_page_init()
{
    load_settings();

    apply_switch_state(objects.sw_sensor_available_temperature_supply_air, g_temp_supply_present);
    apply_switch_state(objects.sw_sensor_available_humidity, g_humidity_present);
    apply_switch_state(objects.sw_sensor_available_co2, g_co2_present);

    if (objects.sw_sensor_available_temperature_supply_air != nullptr) {
        lv_obj_add_event_cb(objects.sw_sensor_available_temperature_supply_air, on_temp_supply_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }
    if (objects.sw_sensor_available_humidity != nullptr) {
        lv_obj_add_event_cb(objects.sw_sensor_available_humidity, on_humidity_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }
    if (objects.sw_sensor_available_co2 != nullptr) {
        lv_obj_add_event_cb(objects.sw_sensor_available_co2, on_co2_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }

    // Nicht bestueckte Sensoren sofort als ungueltig markieren, damit keine alten
    // Werte stehen bleiben.
    if (!g_temp_supply_present) {
        temperature_page_set_temperature_supply_air_invalid();
    }
    if (!g_humidity_present) {
        temperature_page_set_moisture_invalid();
    }
    if (!g_co2_present) {
        temperature_page_set_co2_invalid();
    }
}

bool sensor_settings_is_temperature_supply_air_present()
{
    return g_temp_supply_present;
}

bool sensor_settings_is_humidity_present()
{
    return g_humidity_present;
}

bool sensor_settings_is_co2_present()
{
    return g_co2_present;
}
