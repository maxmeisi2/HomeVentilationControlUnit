#ifndef BYPASS_FILTER_MODULE_H
#define BYPASS_FILTER_MODULE_H

#include <Arduino.h>

enum class BypassMode : uint8_t {
    Auto = 0,
    ManualClosed,
    ManualOpen
};

struct BypassFilterState {
    String status_bypass;
    String filter_life_days;
    String filter_life_percent;
    String working_hours;
    String last_filter_reset;
    bool bypass_moving;
    BypassMode mode;
};

using BypassCommandHandler = bool (*)();

void bypass_filter_module_init();
void bypass_filter_module_tick(uint32_t now_ms);

void bypass_filter_module_set_command_handlers(
    BypassCommandHandler stop_handler,
    BypassCommandHandler close_handler,
    BypassCommandHandler open_handler);

void bypass_filter_module_set_mode(BypassMode mode);
void bypass_filter_module_reset_filter_life();
void bypass_filter_module_set_auto_inputs(float room_temp_c, float outside_temp_c, float room_target_c, float exhaust_temp_c);
void bypass_filter_module_invalidate_auto_inputs();

void bypass_filter_module_set_status_bypass(const String &status_text);
void bypass_filter_module_set_filter_life_days(const String &days_text);
void bypass_filter_module_set_filter_life_percent(const String &percent_text);
void bypass_filter_module_set_last_filter_reset(const String &date_text);

const BypassFilterState &bypass_filter_module_get_state();

#endif
