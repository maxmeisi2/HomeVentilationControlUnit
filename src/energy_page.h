#ifndef ENERGY_PAGE_H
#define ENERGY_PAGE_H

#include <Arduino.h>
#include <stdint.h>

struct EnergyPageInputs {
    float air_flow_m3h;
    float outside_air_c;
    float supply_air_c;
    float extract_air_c;
    float exhaust_air_c;
    int intake_percent;
    int exhaust_percent;
    bool bypass_moving;
    uint32_t now_ms;
};

struct EnergyPageOutputs {
    String realtime_power_w;
    String projected_day_kwh;
    String saved_heat_day_kwh;
    String saved_heat_month_kwh;
    String hourly_average_power_w;
    String monthly_consumption_kwh;
    String heat_recovery_efficiency_percent;
};

void energy_page_init();
void energy_page_tick(const EnergyPageInputs &inputs);
const EnergyPageOutputs &energy_page_get_outputs();

#endif