#include "auto_ventilation_module.h"

#include <math.h>
#include <stdlib.h>

namespace {

int clamp_percent_value(int value)
{
    if (value < 0) {
        return 0;
    }
    if (value > 100) {
        return 100;
    }
    return value;
}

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

int map_linear_clamped(float x, float in_min, float in_max, float out_min, float out_max)
{
    if (in_max <= in_min) {
        return static_cast<int>(out_min + 0.5f);
    }

    float t = (x - in_min) / (in_max - in_min);
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }

    float y = out_min + (out_max - out_min) * t;
    return static_cast<int>(y + 0.5f);
}

} // namespace

int auto_ventilation_module_compute_percent(const TemperaturePageSensorValues &values)
{
    float co2_ppm = 0.0f;
    float humidity_percent = 0.0f;
    float outside_c = 0.0f;
    float exhaust_c = 0.0f;

    bool co2_valid = try_parse_float_strict(values.co2, co2_ppm);
    bool humidity_valid = try_parse_float_strict(values.moisture, humidity_percent);
    bool outside_valid = try_parse_float_strict(values.temperature_outside_air, outside_c);
    bool exhaust_valid = try_parse_float_strict(values.temperature_exhaust_air, exhaust_c);

    int co2_demand = 0;
    if (co2_valid) {
        co2_demand = map_linear_clamped(co2_ppm, 600.0f, 1500.0f, 20.0f, 100.0f);
    }

    int humidity_demand = 0;
    if (humidity_valid) {
        if (humidity_percent <= 65.0f) {
            // Bis 65% RH moderat halten: Nachtmodus (15%) bis Eco (25%).
            humidity_demand = map_linear_clamped(humidity_percent, 40.0f, 65.0f, 15.0f, 25.0f);
        } else {
            // Ueber 65% RH deutlich hochfahren (Eco bis 100%).
            humidity_demand = map_linear_clamped(humidity_percent, 65.0f, 80.0f, 25.0f, 100.0f);
        }
    }

    // Nur tatsaechlich vorhandene Messwerte bestimmen die Anforderung; ohne Daten neutraler Standard.
    int iaq_demand;
    if (co2_valid && humidity_valid) {
        iaq_demand = (co2_demand > humidity_demand) ? co2_demand : humidity_demand;
    } else if (co2_valid) {
        iaq_demand = co2_demand;
    } else if (humidity_valid) {
        iaq_demand = humidity_demand;
    } else {
        iaq_demand = 50;
    }

    int thermal_penalty = 0;
    if (outside_valid && exhaust_valid) {
        float delta_c = fabsf(exhaust_c - outside_c);
        thermal_penalty = map_linear_clamped(delta_c, 5.0f, 25.0f, 0.0f, 20.0f);

        if ((co2_valid && co2_ppm >= 1200.0f) || (humidity_valid && humidity_percent >= 70.0f)) {
            if (thermal_penalty > 5) {
                thermal_penalty = 5;
            }
        }
    }

    int result = iaq_demand - thermal_penalty;
    return clamp_percent_value(result);
}
