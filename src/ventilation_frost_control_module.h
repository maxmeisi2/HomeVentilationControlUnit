#ifndef VENTILATION_FROST_CONTROL_MODULE_H
#define VENTILATION_FROST_CONTROL_MODULE_H

#include <stdint.h>
#include <Arduino.h>

#include "intercom_module.h"

void ventilation_frost_control_module_init();
void ventilation_frost_control_module_tick(
    IntercomModule &intercom,
    uint32_t now_ms,
    const String &outside_temp_text,
    const String &exhaust_temp_text,
    const String &supply_temp_text,
    int requested_supply_percent,
    int selected_ventilation_level,
    int &applied_supply_percent,
    int &applied_exhaust_percent);

#endif
