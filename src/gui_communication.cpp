#include "gui_communication.h"
#include "energy_page.h"
#include "timetable_page.h"
#include "temperature_page.h"
#include "log_page.h"
#include "ui/ui.h" 
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <string>


namespace {
std::string g_txtTime;
std::string g_txtSystemName;
std::string g_txtTemperatureExtractAir;
std::string g_txtAirFlow;
std::string g_txtVentilationLevelName;
std::string g_txtFanPowerConsumption;
std::string g_txtEfficiency;
std::string g_txtTemperatureUnit;
std::string g_txtTemperatureOutsideAir;
std::string g_txtTemperatureSupplyAir;
std::string g_txtAirFlowUnit;
std::string g_txtRoomTempTarget;
std::string g_txtTemperatureExhaustAir;
std::string g_txtMoisture;
std::string g_txtCO2;
std::string g_txtStatusBypass;
std::string g_txtFilterLifeDays;
std::string g_txtFilterLifePercent;
std::string g_txtWorkingHours;
std::string g_txtLastFilterReset;
std::string g_txtTotalPowerConsumption;
std::string g_txtTotalPowerConsumptionPerDay;
std::string g_txtPowerSavingsPerDay;
std::string g_txtPowerSavingsPerMonth;
std::string g_txtTotalPowerConsumptionPerDayMax;
std::string g_txtTotalPowerConsumptionPerMonth;
std::string g_txtConnectedSSID;
std::string g_txtConnectedInfo;
std::string g_txtWlanPassword;
int32_t g_txtAirFlowPercent = 0;
int32_t g_intDimValue = 0;
bool g_hidePasswordInput = false;
char g_air_flow_percent_text[16] = {0};

constexpr int kVentIntake = 0;
constexpr int kVentExhaust = 1;
constexpr int kVentCount = 2;
uint16_t g_vent_angle_tenths[kVentCount] = {0, 0};
uint16_t g_vent_step_tenths[kVentCount] = {0, 0};
uint32_t g_vent_last_rotation_tick_ms[kVentCount] = {0, 0};
bool g_vent_pivot_initialized[kVentCount] = {false, false};
int g_requested_intake_percent = 50;
int g_requested_exhaust_percent = 50;
int g_selected_ventilation_level = 100;

bool try_parse_float_strict(const String &value, float &out)
{
    const char *text = value.c_str();
    if (text == nullptr || *text == '\0') {
        return false;
    }

    char *end_ptr = nullptr;
    float parsed = strtof(text, &end_ptr);
    if (end_ptr == text || end_ptr == nullptr || *end_ptr != '\0') {
        return false;
    }

    out = parsed;
    return true;
}

void set_requested_ventilation_level_percent(int percent)
{
    if (percent < 0) {
        percent = 0;
    }
    if (percent > 100) {
        percent = 100;
    }

    g_requested_intake_percent = percent;
    g_requested_exhaust_percent = percent;
}

} // namespace

static lv_obj_t *resolve_button_obj(lv_obj_t *obj);

extern "C" const char *get_var_txt_time(void) { return g_txtTime.c_str(); }
extern "C" void set_var_txt_time(const char *value) { g_txtTime = value ? value : ""; }
extern "C" const char *get_var_txt_system_name(void) { return g_txtSystemName.c_str(); }
extern "C" void set_var_txt_system_name(const char *value) { g_txtSystemName = value ? value : ""; }
extern "C" const char *get_var_txt_temperature_extract_air(void) { return g_txtTemperatureExtractAir.c_str(); }
extern "C" void set_var_txt_temperature_extract_air(const char *value) { g_txtTemperatureExtractAir = value ? value : ""; }
extern "C" const char *get_var_txt_air_flow(void) { return g_txtAirFlow.c_str(); }
extern "C" void set_var_txt_air_flow(const char *value) { g_txtAirFlow = value ? value : ""; }
extern "C" const char *get_var_txt_air_flow_percent(void) {
    snprintf(g_air_flow_percent_text, sizeof(g_air_flow_percent_text), "%ld", static_cast<long>(g_txtAirFlowPercent));
    return g_air_flow_percent_text;
}
extern "C" void set_var_txt_air_flow_percent(const char *value) {
    if (value == nullptr) {
        g_txtAirFlowPercent = 0;
        return;
    }
    g_txtAirFlowPercent = static_cast<int32_t>(strtol(value, nullptr, 10));
}
extern "C" const char *get_var_txt_air_flow_percent_text(void) {
    snprintf(g_air_flow_percent_text, sizeof(g_air_flow_percent_text), "%ld", static_cast<long>(g_txtAirFlowPercent));
    return g_air_flow_percent_text;
}




extern "C" const char *get_var_txt_ventilation_level_name(void) { return g_txtVentilationLevelName.c_str(); }
extern "C" void set_var_txt_ventilation_level_name(const char *value) { g_txtVentilationLevelName = value ? value : ""; }
extern "C" const char *get_var_txt_fan_power_consumption(void) { return g_txtFanPowerConsumption.c_str(); }
extern "C" void set_var_txt_fan_power_consumption(const char *value) { g_txtFanPowerConsumption = value ? value : ""; }
extern "C" const char *get_var_txt_efficiency(void) { return g_txtEfficiency.c_str(); }
extern "C" void set_var_txt_efficiency(const char *value) { g_txtEfficiency = value ? value : ""; }
extern "C" const char *get_var_txt_temperature_unit(void) { return g_txtTemperatureUnit.c_str(); }
extern "C" void set_var_txt_temperature_unit(const char *value) { g_txtTemperatureUnit = value ? value : ""; }
extern "C" const char *get_var_txt_temperature_outside_air(void) { return g_txtTemperatureOutsideAir.c_str(); }
extern "C" void set_var_txt_temperature_outside_air(const char *value) { g_txtTemperatureOutsideAir = value ? value : ""; }
extern "C" const char *get_var_txt_temperature_supply_air(void) { return g_txtTemperatureSupplyAir.c_str(); }
extern "C" void set_var_txt_temperature_supply_air(const char *value) { g_txtTemperatureSupplyAir = value ? value : ""; }
extern "C" const char *get_var_txt_air_flow_unit(void) { return g_txtAirFlowUnit.c_str(); }
extern "C" void set_var_txt_air_flow_unit(const char *value) { g_txtAirFlowUnit = value ? value : ""; }
extern "C" const char *get_var_txt_room_temp_target(void) { return g_txtRoomTempTarget.c_str(); }
extern "C" void set_var_txt_room_temp_target(const char *value) { g_txtRoomTempTarget = value ? value : ""; }
extern "C" const char *get_var_txt_temperature_exhaust_air(void) { return g_txtTemperatureExhaustAir.c_str(); }
extern "C" void set_var_txt_temperature_exhaust_air(const char *value) { g_txtTemperatureExhaustAir = value ? value : ""; }
extern "C" const char *get_var_txt_moisture(void) { return g_txtMoisture.c_str(); }
extern "C" void set_var_txt_moisture(const char *value) { g_txtMoisture = value ? value : ""; }
extern "C" const char *get_var_txt_co2(void) { return g_txtCO2.c_str(); }
extern "C" void set_var_txt_co2(const char *value) { g_txtCO2 = value ? value : ""; }
extern "C" const char *get_var_txt_status_bypass(void) { return g_txtStatusBypass.c_str(); }
extern "C" void set_var_txt_status_bypass(const char *value) { g_txtStatusBypass = value ? value : ""; }
extern "C" const char *get_var_txt_filter_life_days(void) { return g_txtFilterLifeDays.c_str(); }
extern "C" void set_var_txt_filter_life_days(const char *value) { g_txtFilterLifeDays = value ? value : ""; }
extern "C" const char *get_var_txt_filter_life_percent(void) { return g_txtFilterLifePercent.c_str(); }
extern "C" void set_var_txt_filter_life_percent(const char *value) { g_txtFilterLifePercent = value ? value : ""; }
extern "C" const char *get_var_txt_working_hours(void) { return g_txtWorkingHours.c_str(); }
extern "C" void set_var_txt_working_hours(const char *value) { g_txtWorkingHours = value ? value : ""; }
extern "C" const char *get_var_txt_last_filter_reset(void) { return g_txtLastFilterReset.c_str(); }
extern "C" void set_var_txt_last_filter_reset(const char *value) { g_txtLastFilterReset = value ? value : ""; }
extern "C" const char *get_var_txt_total_power_consumption(void) { return g_txtTotalPowerConsumption.c_str(); }
extern "C" void set_var_txt_total_power_consumption(const char *value) { g_txtTotalPowerConsumption = value ? value : ""; }
extern "C" const char *get_var_txt_total_power_consumption_per_day(void) { return g_txtTotalPowerConsumptionPerDay.c_str(); }
extern "C" void set_var_txt_total_power_consumption_per_day(const char *value) { g_txtTotalPowerConsumptionPerDay = value ? value : ""; }
extern "C" const char *get_var_txt_power_savings_per_day(void) { return g_txtPowerSavingsPerDay.c_str(); }
extern "C" void set_var_txt_power_savings_per_day(const char *value) { g_txtPowerSavingsPerDay = value ? value : ""; }
extern "C" const char *get_var_txt_power_savings_per_month(void) { return g_txtPowerSavingsPerMonth.c_str(); }
extern "C" void set_var_txt_power_savings_per_month(const char *value) { g_txtPowerSavingsPerMonth = value ? value : ""; }
extern "C" const char *get_var_txt_total_power_consumption_per_day_max(void) { return g_txtTotalPowerConsumptionPerDayMax.c_str(); }
extern "C" void set_var_txt_total_power_consumption_per_day_max(const char *value) { g_txtTotalPowerConsumptionPerDayMax = value ? value : ""; }
extern "C" const char *get_var_txt_total_power_consumption_per_month(void) { return g_txtTotalPowerConsumptionPerMonth.c_str(); }
extern "C" void set_var_txt_total_power_consumption_per_month(const char *value) { g_txtTotalPowerConsumptionPerMonth = value ? value : ""; }
extern "C" const char *get_var_txt_connected_ssid(void) { return g_txtConnectedSSID.c_str(); }
extern "C" void set_var_txt_connected_ssid(const char *value) { g_txtConnectedSSID = value ? value : ""; }
extern "C" const char *get_var_txt_connected_info(void) { return g_txtConnectedInfo.c_str(); }
extern "C" void set_var_txt_connected_info(const char *value) { g_txtConnectedInfo = value ? value : ""; }
extern "C" const char *get_var_txt_wlan_password(void) { return g_txtWlanPassword.c_str(); }
extern "C" void set_var_txt_wlan_password(const char *value) { g_txtWlanPassword = value ? value : ""; }
extern "C" bool get_var_hide_password_input(void) { return g_hidePasswordInput; }
extern "C" void set_var_hide_password_input(bool value) { g_hidePasswordInput = value; }
extern "C" int32_t get_var_int_dim_value(void) { return g_intDimValue; }
extern "C" void set_var_int_dim_value(int32_t value) { g_intDimValue = value; }

#include "ui/ui.h"

// Hilfsfunktion: Setzt alle Buttons zurück und aktiviert nur den ausgewählten
static void update_menu_buttons(lv_obj_t * active_btn) {
    // 1. Liste aller deiner Menü-Buttons (Passe die Namen hier an deine ui.h an!)
    lv_obj_t * buttons[] = {
        objects.btn_change_view_ventilation,
        objects.btn_change_view_temperature,
        objects.btn_change_view_bypass_filter,
        objects.btn_change_view_energy,
        objects.btn_change_view_schedule,
        objects.btn_change_view_settings
    };

    lv_obj_t *active_button = resolve_button_obj(active_btn);

    // 2. Zuerst alle CHECKED-Zustände zuverlässig löschen (nur echte Button-Objekte)
    for (lv_obj_t *ref : buttons) {
        lv_obj_t *btn = resolve_button_obj(ref);
        if (btn == nullptr) {
            continue;
        }

        if (lv_obj_has_state(btn, LV_STATE_CHECKED)) {
            lv_obj_clear_state(btn, LV_STATE_CHECKED);
        }

        if (lv_obj_has_state(btn, LV_STATE_FOCUSED)) {
            lv_obj_clear_state(btn, LV_STATE_FOCUSED);
        }
    }

    // 3. Danach ausschließlich den aktiven Eintrag setzen
    if (active_button != nullptr && !lv_obj_has_state(active_button, LV_STATE_CHECKED)) {
        lv_obj_add_state(active_button, LV_STATE_CHECKED);
    }

    if (active_button != nullptr) {
        lv_obj_invalidate(active_button);
    }
}

static void set_tab_if_changed(uint16_t tab_index) {
    if (objects.page_panel == nullptr) {
        return;
    }

    uint16_t current = lv_tabview_get_tab_act(objects.page_panel);
    if (current != tab_index) {
        lv_tabview_set_act(objects.page_panel, tab_index, LV_ANIM_OFF);
    }
}

static lv_obj_t *resolve_button_obj(lv_obj_t *obj) {
    lv_obj_t *cursor = obj;
    while (cursor != nullptr) {
        if (lv_obj_check_type(cursor, &lv_btn_class)) {
            return cursor;
        }
        cursor = lv_obj_get_parent(cursor);
    }
    return nullptr;
}

static void update_ventilation_level_buttons(lv_obj_t *active_btn) {
    lv_obj_t *button_refs[] = {
        objects.btn_ventilation_level_off,
        objects.btn_ventilation_level_night,
        objects.btn_ventilation_level_eco,
        objects.btn_ventilation_level_norm,
        objects.btn_ventilation_level_boost,
        objects.btn_ventilation_level_party,
        objects.btn_ventilation_level_auto
    };

    lv_obj_t *active_button = resolve_button_obj(active_btn);

    for (lv_obj_t *ref : button_refs) {
        lv_obj_t *btn = resolve_button_obj(ref);
        if (btn == nullptr) continue;

        if (btn == active_button) {
            if (!lv_obj_has_state(btn, LV_STATE_CHECKED)) {
                lv_obj_add_state(btn, LV_STATE_CHECKED);
            }
        } else {
            if (lv_obj_has_state(btn, LV_STATE_CHECKED)) {
                lv_obj_clear_state(btn, LV_STATE_CHECKED);
            }
        }
    }
}

static lv_obj_t *button_for_ventilation_level(int level) {
    switch (level) {
        case 0: return objects.btn_ventilation_level_off;
        case 1: return objects.btn_ventilation_level_night;
        case 2: return objects.btn_ventilation_level_eco;
        case 3: return objects.btn_ventilation_level_norm;
        case 4: return objects.btn_ventilation_level_boost;
        case 5: return objects.btn_ventilation_level_party;
        case 100: return objects.btn_ventilation_level_auto;
        default: return nullptr;
    }
}

static void apply_ventilation_level(int level) {
    int previous_level = g_selected_ventilation_level;
    g_selected_ventilation_level = level;

    switch (level) {
        case 0:
            set_var_txt_ventilation_level_name("Aus");
            set_requested_ventilation_level_percent(0);
            break;
        case 1:
            set_var_txt_ventilation_level_name("Nachtmodus");
            set_requested_ventilation_level_percent(15);
            break;
        case 2:
            set_var_txt_ventilation_level_name("Stufe 1 (Eco)");
            set_requested_ventilation_level_percent(25);
            break;
        case 3:
            set_var_txt_ventilation_level_name("Stufe 2 (Normal)");
            set_requested_ventilation_level_percent(50);
            break;
        case 4:
            set_var_txt_ventilation_level_name("Stufe 3 (Boost)");
            set_requested_ventilation_level_percent(85);
            break;
        case 5:
            set_var_txt_ventilation_level_name("Party (Max)");
            set_requested_ventilation_level_percent(100);
            break;
        case 100:
            set_var_txt_ventilation_level_name("Automatik (Luftqualität)");
            set_requested_ventilation_level_percent(50);
            break;
        default:
            set_var_txt_ventilation_level_name("Unbekannter Modus!");
            set_requested_ventilation_level_percent(50);
            break;
    }

    if (level != previous_level) {
        log_page_add("Lueftungsstufe geaendert: " + String(g_txtVentilationLevelName.c_str()));
    }
}

// =============================================================================
// ACTIONS MIT AUTOMATISCHEM BUTTON-RESET
// =============================================================================

extern "C" void action_action_ventilation_clicked(lv_event_t *e) { 
    (void)e; 
    set_tab_if_changed(0);
    update_menu_buttons(objects.btn_change_view_ventilation);
}

extern "C" void action_action_temperature_clicked(lv_event_t *e) { 
    (void)e; 
    set_tab_if_changed(1);
    update_menu_buttons(objects.btn_change_view_temperature);
}

extern "C" void action_action_bypass_filter_clicked(lv_event_t *e) { 
    (void)e; 
    set_tab_if_changed(2);
    update_menu_buttons(objects.btn_change_view_bypass_filter);
}

extern "C" void action_action_energy_clicked(lv_event_t *e) { 
    (void)e; 
    set_tab_if_changed(3);
    update_menu_buttons(objects.btn_change_view_energy);
}

extern "C" void action_action_settings_clicked(lv_event_t *e) { 
    (void)e; 
    set_tab_if_changed(5);
    update_menu_buttons(objects.btn_change_view_settings);
}

extern "C" void action_action_ventilation_level_changed(lv_event_t *e) {
    lv_obj_t *active_btn = lv_event_get_current_target(e);
    update_ventilation_level_buttons(active_btn);

    int level = static_cast<int>(reinterpret_cast<intptr_t>(lv_event_get_user_data(e)));
    apply_ventilation_level(level);
}

// Fuer externe Schnittstellen (z.B. Modbus): setzt Stufe inkl. UI-Button-Hervorhebung, ohne lv_event_t.
bool gui_set_ventilation_level_external(int level) {
    lv_obj_t *btn = button_for_ventilation_level(level);
    if (btn == nullptr) {
        return false;
    }

    update_ventilation_level_buttons(btn);
    apply_ventilation_level(level);
    return true;
}

extern "C" void init_ventilation_level_default_state(void) {
    update_ventilation_level_buttons(objects.btn_ventilation_level_auto);
    set_var_txt_ventilation_level_name("Automatik (Luftqualität)");
    set_requested_ventilation_level_percent(50);
    g_selected_ventilation_level = 100;
    
}

extern "C" void sync_menu_checked_state_to_active_tab(void) {
    if (objects.page_panel == nullptr) {
        return;
    }

    switch (lv_tabview_get_tab_act(objects.page_panel)) {
        case 0:
            update_menu_buttons(objects.btn_change_view_ventilation);
            break;
        case 1:
            update_menu_buttons(objects.btn_change_view_temperature);
            break;
        case 2:
            update_menu_buttons(objects.btn_change_view_bypass_filter);
            break;
        case 3:
            update_menu_buttons(objects.btn_change_view_energy);
            break;
        case 4:
            update_menu_buttons(objects.btn_change_view_schedule);
            break;
        case 5:
            update_menu_buttons(objects.btn_change_view_settings);
            break;
        default:
            break;
    }
}

void gui_push_display_state(const GuiDisplayState &state, const BypassFilterState &bypass_filter)
{
    char air_flow_percent_text[16];
    snprintf(air_flow_percent_text, sizeof(air_flow_percent_text), "%ld", static_cast<long>(state.txt_air_flow_percent));

    set_var_txt_time(state.txt_time.c_str());
    set_var_txt_system_name(state.txt_system_name.c_str());
    set_var_txt_temperature_extract_air(state.txt_temperature_extract_air.c_str());
    set_var_txt_air_flow(state.txt_air_flow.c_str());
    set_var_txt_air_flow_percent(air_flow_percent_text);
    set_var_txt_fan_power_consumption(state.txt_fan_power_consumption.c_str());
    set_var_txt_efficiency(state.txt_efficiency.c_str());
    set_var_txt_temperature_unit(state.txt_temperature_unit.c_str());
    set_var_txt_temperature_outside_air(state.txt_temperature_outside_air.c_str());
    set_var_txt_temperature_supply_air(state.txt_temperature_supply_air.c_str());
    set_var_txt_air_flow_unit(state.txt_air_flow_unit.c_str());
    set_var_txt_room_temp_target(state.txt_room_temp_target.c_str());
    set_var_txt_temperature_exhaust_air(state.txt_temperature_exhaust_air.c_str());
    set_var_txt_moisture(state.txt_moisture.c_str());
    set_var_txt_co2(state.txt_co2.c_str());
    set_var_txt_status_bypass(bypass_filter.status_bypass.c_str());
    set_var_txt_filter_life_days(bypass_filter.filter_life_days.c_str());
    set_var_txt_filter_life_percent(bypass_filter.filter_life_percent.c_str());
    set_var_txt_working_hours(bypass_filter.working_hours.c_str());
    set_var_txt_last_filter_reset(bypass_filter.last_filter_reset.c_str());
    set_var_txt_total_power_consumption(state.txt_total_power_consumption.c_str());
    set_var_txt_total_power_consumption_per_day(state.txt_total_power_consumption_per_day.c_str());
    set_var_txt_power_savings_per_day(state.txt_power_savings_per_day.c_str());
    set_var_txt_power_savings_per_month(state.txt_power_savings_per_month.c_str());
    set_var_txt_total_power_consumption_per_day_max(state.txt_total_power_consumption_per_day_max.c_str());
    set_var_txt_total_power_consumption_per_month(state.txt_total_power_consumption_per_month.c_str());
}

void gui_handle_inactivity_auto_return(uint32_t inactivity_ms)
{
    if (objects.page_panel == nullptr) {
        return;
    }

    if (lv_disp_get_inactive_time(nullptr) < inactivity_ms) {
        return;
    }

    uint16_t current_tab = lv_tabview_get_tab_act(objects.page_panel);
    if (current_tab == 0) {
        return;
    }

    action_action_ventilation_clicked(nullptr);
    timetable_page_flush_pending_save();
}

static void visualize_single_vent(int vent_nr, int percent)
{
    int vent_index = -1;
    lv_obj_t *rotator = nullptr;

    switch (vent_nr) {
        case kVentIntake:
            vent_index = kVentIntake;
            rotator = objects.img_rotator_supply_air;
            break;
        case kVentExhaust:
            vent_index = kVentExhaust;
            rotator = objects.img_rotator_exhaust_air;
            break;
        default:
            return;
    }

    if (vent_index < 0 || rotator == nullptr) {
        return;
    }

    if (!g_vent_pivot_initialized[vent_index]) {
        g_vent_pivot_initialized[vent_index] = true;
        lv_img_set_pivot(rotator, lv_obj_get_width(rotator) / 2, lv_obj_get_height(rotator) / 2);
    }

    if (percent < 0) {
        percent = 0;
    }
    if (percent > 100) {
        percent = 100;
    }

    g_vent_step_tenths[vent_index] = static_cast<uint16_t>((percent * 180) / 100);

    if (g_vent_step_tenths[vent_index] == 0) {
        g_vent_angle_tenths[vent_index] = 0;
        lv_img_set_angle(rotator, 0);
        return;
    }

    uint32_t now_ms = millis();
    if ((now_ms - g_vent_last_rotation_tick_ms[vent_index]) >= 30) {
        g_vent_last_rotation_tick_ms[vent_index] = now_ms;
        g_vent_angle_tenths[vent_index] = static_cast<uint16_t>((g_vent_angle_tenths[vent_index] + g_vent_step_tenths[vent_index]) % 3600U);
        lv_img_set_angle(rotator, static_cast<int16_t>(g_vent_angle_tenths[vent_index]));
    }
}

void gui_visualize_ventilation(int intake_percent, int exhaust_percent)
{
    visualize_single_vent(kVentIntake, intake_percent);
    visualize_single_vent(kVentExhaust, exhaust_percent);
}

void gui_set_error_indicator_active(bool active, const char *reason)
{
    if (objects.indicator_communication_error == nullptr) {
        return;
    }

    static bool s_previous_active = false;
    if (active != s_previous_active) {
        s_previous_active = active;
        if (active) {
            String message = "Kommunikationsfehler erkannt (Intercom)";
            if (reason != nullptr && reason[0] != '\0') {
                message += ": ";
                message += reason;
            }
            message += ".";
            log_page_add(message);
        } else {
            log_page_add("Kommunikationsfehler behoben (Intercom).");
        }
    }

    if (active) {
        lv_obj_clear_state(objects.indicator_communication_error, LV_STATE_DISABLED);
    } else {
        lv_obj_add_state(objects.indicator_communication_error, LV_STATE_DISABLED);
    }
}

void gui_tick_runtime(int intake_percent, int exhaust_percent)
{
    lv_timer_handler();
    ui_tick();
    sync_menu_checked_state_to_active_tab();
    gui_visualize_ventilation(intake_percent, exhaust_percent);
}

void gui_get_requested_ventilation_percents(int &intake_percent, int &exhaust_percent)
{
    intake_percent = g_requested_intake_percent;
    exhaust_percent = g_requested_exhaust_percent;
}

bool gui_is_night_mode_selected()
{
    return g_selected_ventilation_level == 1;
}

int gui_get_selected_ventilation_level()
{
    return g_selected_ventilation_level;
}

void gui_update_display_state_runtime(
    GuiDisplayState &state,
    uint32_t now_ms,
    int intake_percent,
    int exhaust_percent,
    bool bypass_moving)
{
    temperature_page_tick(now_ms);
    const TemperaturePageSensorValues &temp_values = temperature_page_get_values();

    state.txt_room_temp_target = temperature_page_get_room_target_text();
    state.txt_temperature_extract_air = temp_values.temperature_extract_air;
    state.txt_temperature_supply_air = temp_values.temperature_supply_air;
    state.txt_temperature_exhaust_air = temp_values.temperature_exhaust_air;
    state.txt_temperature_outside_air = temp_values.temperature_outside_air;
    state.txt_moisture = temp_values.moisture;
    state.txt_co2 = temp_values.co2;
    int display_air_flow_percent = intake_percent;
    long air_flow_m3h = (static_cast<long>(display_air_flow_percent) * 250L + 50L) / 100L;
    state.txt_air_flow = String(air_flow_m3h);
    state.txt_air_flow_percent = display_air_flow_percent;

    // Ungueltige Temperaturen als NaN uebergeben (nicht 0), damit die WRG/Ersparnis-Berechnung
    // fehlende Sensoren (z.B. optionaler Zuluftsensor) korrekt behandeln kann.
    float energy_outside_c, energy_supply_c, energy_extract_c, energy_exhaust_c;
    if (!try_parse_float_strict(state.txt_temperature_outside_air, energy_outside_c)) energy_outside_c = NAN;
    if (!try_parse_float_strict(state.txt_temperature_supply_air, energy_supply_c)) energy_supply_c = NAN;
    if (!try_parse_float_strict(state.txt_temperature_extract_air, energy_extract_c)) energy_extract_c = NAN;
    if (!try_parse_float_strict(state.txt_temperature_exhaust_air, energy_exhaust_c)) energy_exhaust_c = NAN;

    EnergyPageInputs inputs = {
        state.txt_air_flow.toFloat(),
        energy_outside_c,
        energy_supply_c,
        energy_extract_c,
        energy_exhaust_c,
        intake_percent,
        exhaust_percent,
        bypass_moving,
        now_ms
    };

    energy_page_tick(inputs);

    const EnergyPageOutputs &energy = energy_page_get_outputs();
    state.txt_fan_power_consumption = energy.realtime_power_w;
    state.txt_efficiency = energy.heat_recovery_efficiency_percent;
    state.txt_total_power_consumption = energy.realtime_power_w;
    state.txt_total_power_consumption_per_day = energy.projected_day_kwh;
    state.txt_power_savings_per_day = energy.saved_heat_day_kwh;
    state.txt_power_savings_per_month = energy.saved_heat_month_kwh;
    state.txt_total_power_consumption_per_day_max = energy.hourly_average_power_w;
    state.txt_total_power_consumption_per_month = energy.monthly_consumption_kwh;

    float extract_temp_c = 0.0f;
    float outside_temp_c = 0.0f;
    float exhaust_temp_c = 0.0f;
    bool has_valid_auto_temps =
        try_parse_float_strict(state.txt_temperature_extract_air, extract_temp_c) &&
        try_parse_float_strict(state.txt_temperature_outside_air, outside_temp_c) &&
        try_parse_float_strict(state.txt_temperature_exhaust_air, exhaust_temp_c);

    if (has_valid_auto_temps) {
        bypass_filter_module_set_auto_inputs(
            extract_temp_c,
            outside_temp_c,
            temperature_page_get_room_target_c(),
            exhaust_temp_c);
    } else {
        bypass_filter_module_invalidate_auto_inputs();
    }
}