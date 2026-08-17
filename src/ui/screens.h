#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl/lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_MAIN = 1,
    _SCREEN_ID_LAST = 1
};

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *page_panel;
    lv_obj_t *ventilation_tab;
    lv_obj_t *obj0;
    lv_obj_t *obj1;
    lv_obj_t *obj2;
    lv_obj_t *lbl_current_efficiency;
    lv_obj_t *label_current_efficiency_unit;
    lv_obj_t *lbl_current_level_name;
    lv_obj_t *lbl_current_power_consumption_unit;
    lv_obj_t *lbl_current_flow_percent;
    lv_obj_t *lbl_current_power_consumption;
    lv_obj_t *obj3;
    lv_obj_t *obj4;
    lv_obj_t *obj5;
    lv_obj_t *obj6;
    lv_obj_t *img_rotator_supply_air;
    lv_obj_t *img_rotator_exhaust_air;
    lv_obj_t *obj7;
    lv_obj_t *lbl_current_flow;
    lv_obj_t *lbl_current_flow_unit;
    lv_obj_t *btn_ventilation_level_off;
    lv_obj_t *obj8;
    lv_obj_t *obj9;
    lv_obj_t *obj10;
    lv_obj_t *btn_ventilation_level_eco;
    lv_obj_t *obj11;
    lv_obj_t *obj12;
    lv_obj_t *btn_ventilation_level_norm;
    lv_obj_t *obj13;
    lv_obj_t *obj14;
    lv_obj_t *btn_ventilation_level_boost;
    lv_obj_t *obj15;
    lv_obj_t *btn_ventilation_level_night;
    lv_obj_t *obj16;
    lv_obj_t *obj17;
    lv_obj_t *btn_ventilation_level_party;
    lv_obj_t *obj18;
    lv_obj_t *obj19;
    lv_obj_t *btn_ventilation_level_auto;
    lv_obj_t *obj20;
    lv_obj_t *obj21;
    lv_obj_t *obj22;
    lv_obj_t *obj23;
    lv_obj_t *lbl_ventilation_temp_outside_air;
    lv_obj_t *lbl_temperature_unit_1;
    lv_obj_t *obj24;
    lv_obj_t *obj25;
    lv_obj_t *lbl_ventilation_temp_supply_air;
    lv_obj_t *lbl_temperature_unit_2;
    lv_obj_t *temperature_tab;
    lv_obj_t *obj26;
    lv_obj_t *obj27;
    lv_obj_t *lbl_room_temp_target;
    lv_obj_t *lbl_temperature_unit_3;
    lv_obj_t *obj28;
    lv_obj_t *lbl_current_flow_1;
    lv_obj_t *btn_room_temp_target_decrease;
    lv_obj_t *btn_room_temp_target_increase;
    lv_obj_t *obj29;
    lv_obj_t *obj30;
    lv_obj_t *lbl_room_temp_target_1;
    lv_obj_t *lbl_temperature_unit_4;
    lv_obj_t *obj31;
    lv_obj_t *obj32;
    lv_obj_t *obj33;
    lv_obj_t *lbl_room_temp_target_2;
    lv_obj_t *lbl_temperature_unit_5;
    lv_obj_t *obj34;
    lv_obj_t *obj35;
    lv_obj_t *obj36;
    lv_obj_t *lbl_room_temp_target_3;
    lv_obj_t *lbl_temperature_unit_6;
    lv_obj_t *obj37;
    lv_obj_t *obj38;
    lv_obj_t *obj39;
    lv_obj_t *lbl_room_temp_target_4;
    lv_obj_t *lbl_temperature_unit_7;
    lv_obj_t *obj40;
    lv_obj_t *obj41;
    lv_obj_t *obj42;
    lv_obj_t *lbl_room_temp_target_5;
    lv_obj_t *obj43;
    lv_obj_t *lbl_current_efficiency_1;
    lv_obj_t *lbl_room_temp_target_7;
    lv_obj_t *obj44;
    lv_obj_t *obj45;
    lv_obj_t *obj46;
    lv_obj_t *lbl_moisture;
    lv_obj_t *obj47;
    lv_obj_t *obj48;
    lv_obj_t *obj49;
    lv_obj_t *obj50;
    lv_obj_t *lbl_moisture_1;
    lv_obj_t *obj51;
    lv_obj_t *bypass_filter_tab;
    lv_obj_t *obj52;
    lv_obj_t *obj53;
    lv_obj_t *obj54;
    lv_obj_t *obj55;
    lv_obj_t *obj56;
    lv_obj_t *lbl_current_bypass_state;
    lv_obj_t *btn_bypass_auto;
    lv_obj_t *btn_bypass_manual_off;
    lv_obj_t *btn_bypass_manual_on;
    lv_obj_t *obj57;
    lv_obj_t *obj58;
    lv_obj_t *obj59;
    lv_obj_t *obj60;
    lv_obj_t *btn_filter_reset;
    lv_obj_t *bar_filter_life;
    lv_obj_t *lbl_filter_life_days;
    lv_obj_t *lbl_filter_life_percent;
    lv_obj_t *lbl_working_hours;
    lv_obj_t *lbl_last_fitlter_reset;
    lv_obj_t *energy_tab;
    lv_obj_t *obj61;
    lv_obj_t *obj62;
    lv_obj_t *lbl_total_power_consumption;
    lv_obj_t *obj63;
    lv_obj_t *obj64;
    lv_obj_t *obj65;
    lv_obj_t *obj66;
    lv_obj_t *lbl_total_power_consumption_per_day;
    lv_obj_t *lbl_total_power_consumption_per_day_1;
    lv_obj_t *obj67;
    lv_obj_t *obj68;
    lv_obj_t *lbl_total_power_consumption_1;
    lv_obj_t *obj69;
    lv_obj_t *obj70;
    lv_obj_t *obj71;
    lv_obj_t *obj72;
    lv_obj_t *lbl_total_power_consumption_per_day_2;
    lv_obj_t *lbl_total_power_consumption_per_day_3;
    lv_obj_t *obj73;
    lv_obj_t *obj74;
    lv_obj_t *obj75;
    lv_obj_t *obj76;
    lv_obj_t *lbl_total_power_consumption_per_day_max;
    lv_obj_t *lbl_total_power_consumption_per_day_5;
    lv_obj_t *chart_power_power_consumption;
    lv_obj_t *obj77;
    lv_obj_t *obj78;
    lv_obj_t *lbl_total_power_consumption_per_day_max_1;
    lv_obj_t *lbl_total_power_consumption_per_day_6;
    lv_obj_t *timetable_tab;
    lv_obj_t *obj79;
    lv_obj_t *lst_time_table;
    lv_obj_t *btn_bypass_auto_3;
    lv_obj_t *obj80;
    lv_obj_t *btn_bypass_auto_2;
    lv_obj_t *obj81;
    lv_obj_t *setting_tab;
    lv_obj_t *pn_wlan_password_input;
    lv_obj_t *ta_wlan_password;
    lv_obj_t *btn_cancel_password_input;
    lv_obj_t *obj82;
    lv_obj_t *obj83;
    lv_obj_t *obj84;
    lv_obj_t *obj85;
    lv_obj_t *btn_refresh_current_connection;
    lv_obj_t *lst_found_wlan_networks;
    lv_obj_t *clock_setting_hour;
    lv_obj_t *btn_hour_inc;
    lv_obj_t *btn_hour_dec;
    lv_obj_t *clock_setting_minute;
    lv_obj_t *btn_minute_inc;
    lv_obj_t *btn_minute_dec;
    lv_obj_t *timezone_selector;
    lv_obj_t *sw_time_source;
    lv_obj_t *sw_daylight_saving_time;
    lv_obj_t *minutes_fade_out;
    lv_obj_t *btn_minute_fadeout_inc;
    lv_obj_t *btn_minute_fadeout_dec;
    lv_obj_t *slider_dimmed_substract_value;
    lv_obj_t *sw_display_turnoff_enable;
    lv_obj_t *select_display_turnoff_time_start;
    lv_obj_t *select_display_turnoff_time_end;
    lv_obj_t *sw_modbus_enable;
    lv_obj_t *txt_modbus_port;
    lv_obj_t *kb_modbus_port;
    lv_obj_t *txt_log_view;
    lv_obj_t *sw_sensor_available_temperature_supply_air;
    lv_obj_t *sw_sensor_available_humidity;
    lv_obj_t *sw_sensor_available_co2;
    lv_obj_t *sw_activate_summer_switchoff;
    lv_obj_t *tab_buttons_panel;
    lv_obj_t *btn_change_view_ventilation;
    lv_obj_t *btn_change_view_temperature;
    lv_obj_t *btn_change_view_bypass_filter;
    lv_obj_t *btn_change_view_energy;
    lv_obj_t *btn_change_view_schedule;
    lv_obj_t *btn_change_view_settings;
    lv_obj_t *obj86;
    lv_obj_t *lbl_time_display;
    lv_obj_t *lbl_system_name_display;
    lv_obj_t *system_name_display_spacer;
    lv_obj_t *indicator_freeze;
    lv_obj_t *indicator_connection;
    lv_obj_t *indicator_filter;
    lv_obj_t *indicator_system_error;
    lv_obj_t *indicator_communication_error;
    lv_obj_t *lbl_temperature_unit;
    lv_obj_t *lbl_ventilation_temp_extract_air;
    lv_obj_t *indicator_heat;
    lv_obj_t *obj87;
    lv_obj_t *obj88;
} objects_t;

extern objects_t objects;

void create_screen_main();
void tick_screen_main();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/