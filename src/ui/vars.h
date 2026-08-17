#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_TXT_TEMPERATURE_EXTRACT_AIR = 0,
    FLOW_GLOBAL_VARIABLE_TXT_AIR_FLOW = 1,
    FLOW_GLOBAL_VARIABLE_TXT_AIR_FLOW_PERCENT = 2,
    FLOW_GLOBAL_VARIABLE_TXT_VENTILATION_LEVEL_NAME = 3,
    FLOW_GLOBAL_VARIABLE_TXT_FAN_POWER_CONSUMPTION = 4,
    FLOW_GLOBAL_VARIABLE_TXT_EFFICIENCY = 5,
    FLOW_GLOBAL_VARIABLE_TXT_TEMPERATURE_UNIT = 6,
    FLOW_GLOBAL_VARIABLE_TXT_TEMPERATURE_OUTSIDE_AIR = 7,
    FLOW_GLOBAL_VARIABLE_TXT_TEMPERATURE_SUPPLY_AIR = 8,
    FLOW_GLOBAL_VARIABLE_TXT_AIR_FLOW_UNIT = 9,
    FLOW_GLOBAL_VARIABLE_TXT_ROOM_TEMP_TARGET = 10,
    FLOW_GLOBAL_VARIABLE_TXT_TEMPERATURE_EXHAUST_AIR = 11,
    FLOW_GLOBAL_VARIABLE_TXT_MOISTURE = 12,
    FLOW_GLOBAL_VARIABLE_TXT_CO2 = 13,
    FLOW_GLOBAL_VARIABLE_TXT_STATUS_BYPASS = 14,
    FLOW_GLOBAL_VARIABLE_TXT_FILTER_LIFE_DAYS = 15,
    FLOW_GLOBAL_VARIABLE_TXT_FILTER_LIFE_PERCENT = 16,
    FLOW_GLOBAL_VARIABLE_TXT_WORKING_HOURS = 17,
    FLOW_GLOBAL_VARIABLE_TXT_LAST_FILTER_RESET = 18,
    FLOW_GLOBAL_VARIABLE_TXT_TOTAL_POWER_CONSUMPTION = 19,
    FLOW_GLOBAL_VARIABLE_TXT_TOTAL_POWER_CONSUMPTION_PER_DAY = 20,
    FLOW_GLOBAL_VARIABLE_TXT_POWER_SAVINGS_PER_DAY = 21,
    FLOW_GLOBAL_VARIABLE_TXT_POWER_SAVINGS_PER_MONTH = 22,
    FLOW_GLOBAL_VARIABLE_TXT_TOTAL_POWER_CONSUMPTION_PER_DAY_MAX = 23,
    FLOW_GLOBAL_VARIABLE_TXT_TOTAL_POWER_CONSUMPTION_PER_MONTH = 24,
    FLOW_GLOBAL_VARIABLE_TXT_CONNECTED_SSID = 25,
    FLOW_GLOBAL_VARIABLE_TXT_CONNECTED_INFO = 26,
    FLOW_GLOBAL_VARIABLE_TXT_WLAN_PASSWORD = 27,
    FLOW_GLOBAL_VARIABLE_HIDE_PASSWORD_INPUT = 28,
    FLOW_GLOBAL_VARIABLE_INT_DIM_VALUE = 29
};

// Native global variables

extern const char *get_var_txt_time();
extern void set_var_txt_time(const char *value);
extern const char *get_var_txt_system_name();
extern void set_var_txt_system_name(const char *value);
extern const char *get_var_txt_temperature_extract_air();
extern void set_var_txt_temperature_extract_air(const char *value);
extern const char *get_var_txt_air_flow();
extern void set_var_txt_air_flow(const char *value);
extern const char *get_var_txt_air_flow_percent();
extern void set_var_txt_air_flow_percent(const char *value);
extern const char *get_var_txt_ventilation_level_name();
extern void set_var_txt_ventilation_level_name(const char *value);
extern const char *get_var_txt_fan_power_consumption();
extern void set_var_txt_fan_power_consumption(const char *value);
extern const char *get_var_txt_efficiency();
extern void set_var_txt_efficiency(const char *value);
extern const char *get_var_txt_temperature_unit();
extern void set_var_txt_temperature_unit(const char *value);
extern const char *get_var_txt_temperature_outside_air();
extern void set_var_txt_temperature_outside_air(const char *value);
extern const char *get_var_txt_temperature_supply_air();
extern void set_var_txt_temperature_supply_air(const char *value);
extern const char *get_var_txt_air_flow_unit();
extern void set_var_txt_air_flow_unit(const char *value);
extern const char *get_var_txt_room_temp_target();
extern void set_var_txt_room_temp_target(const char *value);
extern const char *get_var_txt_temperature_exhaust_air();
extern void set_var_txt_temperature_exhaust_air(const char *value);
extern const char *get_var_txt_moisture();
extern void set_var_txt_moisture(const char *value);
extern const char *get_var_txt_co2();
extern void set_var_txt_co2(const char *value);
extern const char *get_var_txt_status_bypass();
extern void set_var_txt_status_bypass(const char *value);
extern const char *get_var_txt_filter_life_days();
extern void set_var_txt_filter_life_days(const char *value);
extern const char *get_var_txt_filter_life_percent();
extern void set_var_txt_filter_life_percent(const char *value);
extern const char *get_var_txt_working_hours();
extern void set_var_txt_working_hours(const char *value);
extern const char *get_var_txt_last_filter_reset();
extern void set_var_txt_last_filter_reset(const char *value);
extern const char *get_var_txt_total_power_consumption();
extern void set_var_txt_total_power_consumption(const char *value);
extern const char *get_var_txt_total_power_consumption_per_day();
extern void set_var_txt_total_power_consumption_per_day(const char *value);
extern const char *get_var_txt_power_savings_per_day();
extern void set_var_txt_power_savings_per_day(const char *value);
extern const char *get_var_txt_power_savings_per_month();
extern void set_var_txt_power_savings_per_month(const char *value);
extern const char *get_var_txt_total_power_consumption_per_day_max();
extern void set_var_txt_total_power_consumption_per_day_max(const char *value);
extern const char *get_var_txt_total_power_consumption_per_month();
extern void set_var_txt_total_power_consumption_per_month(const char *value);
extern const char *get_var_txt_connected_ssid();
extern void set_var_txt_connected_ssid(const char *value);
extern const char *get_var_txt_connected_info();
extern void set_var_txt_connected_info(const char *value);
extern const char *get_var_txt_wlan_password();
extern void set_var_txt_wlan_password(const char *value);
extern bool get_var_hide_password_input();
extern void set_var_hide_password_input(bool value);
extern int32_t get_var_int_dim_value();
extern void set_var_int_dim_value(int32_t value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/