#ifndef GUI_COMMUNICATION_H
#define GUI_COMMUNICATION_H

#include <stdbool.h>
#include <stdint.h>

#include <lvgl/lvgl.h>
#include "ui/vars.h"

#ifdef __cplusplus
#include <Arduino.h>
#include "bypass_filter_module.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern const char *get_var_txt_time(void);
extern void set_var_txt_time(const char *value);
extern const char *get_var_txt_system_name(void);
extern void set_var_txt_system_name(const char *value);
extern const char *get_var_txt_temperature_extract_air(void);
extern void set_var_txt_temperature_extract_air(const char *value);
extern const char *get_var_txt_air_flow(void);
extern void set_var_txt_air_flow(const char *value);
extern const char *get_var_txt_air_flow_percent_text(void);
extern const char *get_var_txt_ventilation_level_name(void);
extern void set_var_txt_ventilation_level_name(const char *value);
extern const char *get_var_txt_fan_power_consumption(void);
extern void set_var_txt_fan_power_consumption(const char *value);
extern const char *get_var_txt_efficiency(void);
extern void set_var_txt_efficiency(const char *value);
extern const char *get_var_txt_temperature_unit(void);
extern void set_var_txt_temperature_unit(const char *value);
extern const char *get_var_txt_temperature_outside_air(void);
extern void set_var_txt_temperature_outside_air(const char *value);
extern const char *get_var_txt_temperature_supply_air(void);
extern void set_var_txt_temperature_supply_air(const char *value);
extern const char *get_var_txt_air_flow_unit(void);
extern void set_var_txt_air_flow_unit(const char *value);
extern const char *get_var_txt_room_temp_target(void);
extern void set_var_txt_room_temp_target(const char *value);
extern const char *get_var_txt_temperature_exhaust_air(void);
extern void set_var_txt_temperature_exhaust_air(const char *value);
extern const char *get_var_txt_moisture(void);
extern void set_var_txt_moisture(const char *value);
extern const char *get_var_txt_co2(void);
extern void set_var_txt_co2(const char *value);
extern const char *get_var_txt_status_bypass(void);
extern void set_var_txt_status_bypass(const char *value);
extern const char *get_var_txt_filter_life_days(void);
extern void set_var_txt_filter_life_days(const char *value);
extern const char *get_var_txt_filter_life_percent(void);
extern void set_var_txt_filter_life_percent(const char *value);
extern const char *get_var_txt_working_hours(void);
extern void set_var_txt_working_hours(const char *value);
extern const char *get_var_txt_last_filter_reset(void);
extern void set_var_txt_last_filter_reset(const char *value);
extern const char *get_var_txt_total_power_consumption(void);
extern void set_var_txt_total_power_consumption(const char *value);
extern const char *get_var_txt_total_power_consumption_per_day(void);
extern void set_var_txt_total_power_consumption_per_day(const char *value);
extern const char *get_var_txt_power_savings_per_day(void);
extern void set_var_txt_power_savings_per_day(const char *value);
extern const char *get_var_txt_power_savings_per_month(void);
extern void set_var_txt_power_savings_per_month(const char *value);
extern const char *get_var_txt_total_power_consumption_per_day_max(void);
extern void set_var_txt_total_power_consumption_per_day_max(const char *value);
extern const char *get_var_txt_total_power_consumption_per_month(void);
extern void set_var_txt_total_power_consumption_per_month(const char *value);
extern const char *get_var_txt_connected_ssid(void);
extern void set_var_txt_connected_ssid(const char *value);
extern const char *get_var_txt_connected_info(void);
extern void set_var_txt_connected_info(const char *value);
extern const char *get_var_txt_wlan_password(void);
extern void set_var_txt_wlan_password(const char *value);
extern bool get_var_hide_password_input(void);
extern void set_var_hide_password_input(bool value);

extern void action_action_ventilation_clicked(lv_event_t *e);
extern void action_action_temperature_clicked(lv_event_t *e);
extern void action_action_bypass_filter_clicked(lv_event_t *e);
extern void action_action_energy_clicked(lv_event_t *e);
extern void action_action_timetable_clicked(lv_event_t *e);
extern void action_action_settings_clicked(lv_event_t *e);

extern void action_action_ventilation_level_changed(lv_event_t *e);
extern void init_ventilation_level_default_state(void);
extern void sync_menu_checked_state_to_active_tab(void);


#ifdef __cplusplus
}

struct GuiDisplayState {
	String txt_time = "00:00";
	String txt_system_name = "EuroAir 250 XT";
	String txt_temperature_extract_air = "22.0";
	String txt_air_flow = "150";
	int32_t txt_air_flow_percent = 15;
	String txt_fan_power_consumption = "18";
	String txt_efficiency = "87";
	String txt_temperature_unit = "°C";
	String txt_temperature_outside_air = "12.4";
	String txt_temperature_supply_air = "20.1";
	String txt_air_flow_unit = "m³/h";
	String txt_room_temp_target = "21.0";
	String txt_temperature_exhaust_air = "23.3";
	String txt_moisture = "45";
	String txt_co2 = "680";
	String txt_working_hours = "1250";
	String txt_total_power_consumption = "215";
	String txt_total_power_consumption_per_day = "2.8";
	String txt_power_savings_per_day = "0.6";
	String txt_power_savings_per_month = "18";
	String txt_total_power_consumption_per_day_max = "4.1";
	String txt_total_power_consumption_per_month = "84";
};

void gui_push_display_state(const GuiDisplayState &state, const BypassFilterState &bypass_filter);
void gui_handle_inactivity_auto_return(uint32_t inactivity_ms);
void gui_visualize_ventilation(int intake_percent, int exhaust_percent);
void gui_set_error_indicator_active(bool active, const char *reason);
void gui_tick_runtime(int intake_percent, int exhaust_percent);
void gui_get_requested_ventilation_percents(int &intake_percent, int &exhaust_percent);
bool gui_is_night_mode_selected();
int gui_get_selected_ventilation_level();
bool gui_set_ventilation_level_external(int level);
void gui_update_display_state_runtime(
	GuiDisplayState &state,
	uint32_t now_ms,
	int intake_percent,
	int exhaust_percent,
	bool bypass_moving);
#endif

#endif
