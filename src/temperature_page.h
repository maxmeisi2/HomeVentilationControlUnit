#ifndef TEMPERATURE_PAGE_H
#define TEMPERATURE_PAGE_H

#include <Arduino.h>
#include <stdint.h>

struct TemperaturePageSensorValues {
    String temperature_extract_air;
    String temperature_supply_air;
    String temperature_exhaust_air;
    String temperature_outside_air;
    String moisture;
    String co2;
};

void temperature_page_init();
void temperature_page_tick(uint32_t now_ms);
const TemperaturePageSensorValues &temperature_page_get_values();
float temperature_page_get_room_target_c();
String temperature_page_get_room_target_text();
void temperature_page_adjust_room_target(float delta_c);
void temperature_page_set_room_target_c(float target_c);

void temperature_page_set_temperature_extract_air_c(float value_c);
void temperature_page_set_temperature_supply_air_c(float value_c);
void temperature_page_set_temperature_exhaust_air_c(float value_c);
void temperature_page_set_temperature_outside_air_c(float value_c);
void temperature_page_set_moisture_percent(float value_percent);
void temperature_page_set_co2_ppm(float value_ppm);
void temperature_page_set_temperature_outside_air_invalid();
void temperature_page_set_temperature_supply_air_invalid();
void temperature_page_set_temperature_extract_air_invalid();
void temperature_page_set_temperature_exhaust_air_invalid();
void temperature_page_set_moisture_invalid();
void temperature_page_set_co2_invalid();

#endif
