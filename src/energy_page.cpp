#include "energy_page.h"

#include <math.h>
#include <string.h>
#include <time.h>

#include <Preferences.h>
#include <lvgl/lvgl.h>

#include "ui/ui.h"

namespace {

constexpr uint8_t kHistoryHours = 24;
constexpr uint32_t kHourMs = 3600000UL;
constexpr float kBaseElectronicsPowerW = 14.4f;
constexpr float kFanFullLoadPowerW = 75.0f;
constexpr float kBypassMovementPowerW = 1.0f;
constexpr float kHeatRecoveryFactorWPerM3hK = 0.34f;

constexpr const char *kPrefsNamespace = "hvac_state";
constexpr const char *kPrefsMonthEnergyKey = "en_month_wh";
constexpr const char *kPrefsMonthKeyKey = "en_month_key";
constexpr uint32_t kMonthEnergySaveIntervalMs = 60000UL; // persist at most once per minute

EnergyPageOutputs g_outputs;
lv_chart_series_t *g_power_series = nullptr;
lv_coord_t g_hourly_average_history[kHistoryHours] = {0};
uint32_t g_current_hour_started_ms = 0;
uint32_t g_last_sample_ms = 0;
double g_current_hour_power_sum_wms = 0.0;
uint32_t g_current_hour_duration_ms = 0;
uint8_t g_filled_history_hours = 0;

double g_month_energy_wh = 0.0;
int32_t g_month_key = -1; // year*12+month, -1 = unbekannt (RTC noch nicht synchronisiert)
uint32_t g_last_month_energy_save_ms = 0;

int clamp_percent(int value)
{
    if (value < 0) {
        return 0;
    }
    if (value > 100) {
        return 100;
    }
    return value;
}

float clamp_fraction(float value)
{
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > 1.0f) {
        return 1.0f;
    }
    return value;
}

double calculate_realtime_power_w(const EnergyPageInputs &inputs)
{
    float intake_fraction = clamp_fraction(static_cast<float>(clamp_percent(inputs.intake_percent)) / 100.0f);
    float exhaust_fraction = clamp_fraction(static_cast<float>(clamp_percent(inputs.exhaust_percent)) / 100.0f);

    double fan_power_w = (static_cast<double>(intake_fraction) + static_cast<double>(exhaust_fraction)) * kFanFullLoadPowerW;
    double bypass_power_w = inputs.bypass_moving ? kBypassMovementPowerW : 0.0;
    return static_cast<double>(kBaseElectronicsPowerW) + fan_power_w + bypass_power_w;
}

double calculate_saved_heat_power_w(const EnergyPageInputs &inputs)
{
    // Zurueckgewonnene Temperaturdifferenz: bevorzugt zuluftseitig (Zuluft - Aussen),
    // ohne Zuluftsensor abluftseitig (Abluft - Fortluft, bei ausgeglichenem WT gleichwertig).
    double recovered_delta_c;
    if (!isnan(inputs.supply_air_c) && !isnan(inputs.outside_air_c)) {
        recovered_delta_c = static_cast<double>(inputs.supply_air_c) - static_cast<double>(inputs.outside_air_c);
    } else if (!isnan(inputs.extract_air_c) && !isnan(inputs.exhaust_air_c)) {
        recovered_delta_c = static_cast<double>(inputs.extract_air_c) - static_cast<double>(inputs.exhaust_air_c);
    } else {
        return 0.0;
    }

    if (recovered_delta_c < 0.0) {
        recovered_delta_c = 0.0;
    }

    if (inputs.air_flow_m3h <= 0.0f || recovered_delta_c <= 0.0) {
        return 0.0;
    }

    return static_cast<double>(inputs.air_flow_m3h) * recovered_delta_c * kHeatRecoveryFactorWPerM3hK;
}

double calculate_heat_recovery_efficiency_percent(const EnergyPageInputs &inputs)
{
    double outside = static_cast<double>(inputs.outside_air_c);
    double extract = static_cast<double>(inputs.extract_air_c);
    if (isnan(outside) || isnan(extract)) {
        return 0.0;
    }

    double denominator = extract - outside;
    if (denominator <= 0.0) {
        return 0.0;
    }

    double efficiency;
    if (!isnan(inputs.supply_air_c)) {
        // Zuluftseitig: (Zuluft - Aussen) / (Abluft - Aussen)
        efficiency = ((static_cast<double>(inputs.supply_air_c) - outside) / denominator) * 100.0;
    } else if (!isnan(inputs.exhaust_air_c)) {
        // Abluftseitig (kein Zuluftsensor): (Abluft - Fortluft) / (Abluft - Aussen)
        efficiency = ((extract - static_cast<double>(inputs.exhaust_air_c)) / denominator) * 100.0;
    } else {
        return 0.0;
    }

    if (efficiency < 0.0) {
        return 0.0;
    }
    if (efficiency > 100.0) {
        return 100.0;
    }
    return efficiency;
}

double current_hour_average_power_w(double fallback_power_w)
{
    if (g_current_hour_duration_ms == 0) {
        return fallback_power_w;
    }

    return g_current_hour_power_sum_wms / static_cast<double>(g_current_hour_duration_ms);
}

double max_hourly_average_power_w(double current_hour_average_w)
{
    double max_value = current_hour_average_w;
    for (uint8_t i = 0; i < g_filled_history_hours; ++i) {
        if (static_cast<double>(g_hourly_average_history[i]) > max_value) {
            max_value = static_cast<double>(g_hourly_average_history[i]);
        }
    }
    return max_value;
}

void refresh_power_chart(double current_hour_average_w)
{
    if (objects.chart_power_power_consumption == nullptr || g_power_series == nullptr) {
        return;
    }

    g_hourly_average_history[kHistoryHours - 1U] = static_cast<lv_coord_t>(lround(current_hour_average_w));

    double max_value = max_hourly_average_power_w(current_hour_average_w);
    lv_coord_t upper_range = static_cast<lv_coord_t>(lround(max_value + 25.0));
    if (upper_range < 100) {
        upper_range = 100;
    }

    lv_chart_set_range(objects.chart_power_power_consumption, LV_CHART_AXIS_PRIMARY_Y, 0, upper_range);
    lv_chart_refresh(objects.chart_power_power_consumption);
}

void rollover_hour_if_needed(uint32_t now_ms, double current_hour_average_w)
{
    if (g_current_hour_started_ms == 0U) {
        g_current_hour_started_ms = now_ms;
        return;
    }

    if ((now_ms - g_current_hour_started_ms) < kHourMs) {
        return;
    }

    memmove(&g_hourly_average_history[0], &g_hourly_average_history[1], sizeof(g_hourly_average_history[0]) * (kHistoryHours - 1U));
    g_hourly_average_history[kHistoryHours - 1U] = static_cast<lv_coord_t>(lround(current_hour_average_w));

    if (g_filled_history_hours < (kHistoryHours - 1U)) {
        g_filled_history_hours++;
    }

    g_current_hour_started_ms = now_ms;
    g_current_hour_power_sum_wms = 0.0;
    g_current_hour_duration_ms = 0;
}

String format_watts(double value)
{
    return String(value, 1);
}

String format_kwh(double value)
{
    return String(value, 2);
}

int32_t current_month_key()
{
    time_t now = time(nullptr);
    struct tm timeinfo;
    if (now <= 0 || localtime_r(&now, &timeinfo) == nullptr) {
        return -1;
    }
    return (timeinfo.tm_year + 1900) * 12 + timeinfo.tm_mon;
}

void save_month_energy_to_flash()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, false)) {
        return;
    }
    prefs.putFloat(kPrefsMonthEnergyKey, static_cast<float>(g_month_energy_wh));
    prefs.putInt(kPrefsMonthKeyKey, static_cast<int32_t>(g_month_key));
    prefs.end();
}

void load_month_energy_from_flash()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, true)) {
        return;
    }
    g_month_energy_wh = static_cast<double>(prefs.getFloat(kPrefsMonthEnergyKey, 0.0f));
    g_month_key = prefs.getInt(kPrefsMonthKeyKey, -1);
    prefs.end();
}

// Echte kumulierte Energie (Wh) statt Hochrechnung, damit der Wert im Laufe des Monats langsam anwaechst.
void accumulate_month_energy(double realtime_power_w, uint32_t delta_ms, uint32_t now_ms)
{
    int32_t key = current_month_key();
    if (key >= 0) {
        if (g_month_key >= 0 && key != g_month_key) {
            g_month_energy_wh = 0.0;
        }
        g_month_key = key;
    }

    g_month_energy_wh += realtime_power_w * static_cast<double>(delta_ms) / 3600000.0;

    if (g_last_month_energy_save_ms == 0U || (now_ms - g_last_month_energy_save_ms) >= kMonthEnergySaveIntervalMs) {
        g_last_month_energy_save_ms = now_ms;
        save_month_energy_to_flash();
    }
}

} // namespace

void energy_page_init()
{
    if (objects.chart_power_power_consumption != nullptr) {
        lv_chart_set_type(objects.chart_power_power_consumption, LV_CHART_TYPE_LINE);
        lv_chart_set_point_count(objects.chart_power_power_consumption, kHistoryHours);
        lv_chart_set_range(objects.chart_power_power_consumption, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
        lv_chart_set_div_line_count(objects.chart_power_power_consumption, 4, 6);
        lv_obj_set_style_line_width(objects.chart_power_power_consumption, 2, LV_PART_ITEMS | LV_STATE_DEFAULT);

        g_power_series = lv_chart_add_series(objects.chart_power_power_consumption, lv_color_hex(0x01b2d1), LV_CHART_AXIS_PRIMARY_Y);
        lv_chart_set_ext_y_array(objects.chart_power_power_consumption, g_power_series, g_hourly_average_history);
        lv_chart_refresh(objects.chart_power_power_consumption);
    }

    load_month_energy_from_flash();
}

void energy_page_tick(const EnergyPageInputs &inputs)
{
    double realtime_power_w = calculate_realtime_power_w(inputs);
    double saved_heat_power_w = calculate_saved_heat_power_w(inputs);
    double efficiency_percent = calculate_heat_recovery_efficiency_percent(inputs);

    if (g_last_sample_ms == 0U) {
        g_last_sample_ms = inputs.now_ms;
        g_current_hour_started_ms = inputs.now_ms;
    }

    uint32_t delta_ms = inputs.now_ms - g_last_sample_ms;
    g_last_sample_ms = inputs.now_ms;

    g_current_hour_power_sum_wms += realtime_power_w * static_cast<double>(delta_ms);
    g_current_hour_duration_ms += delta_ms;
    accumulate_month_energy(realtime_power_w, delta_ms, inputs.now_ms);

    double current_hour_avg_w = current_hour_average_power_w(realtime_power_w);
    rollover_hour_if_needed(inputs.now_ms, current_hour_avg_w);

    current_hour_avg_w = current_hour_average_power_w(realtime_power_w);
    double max_hour_avg_w = max_hourly_average_power_w(current_hour_avg_w);

    g_outputs.realtime_power_w = format_watts(realtime_power_w);
    g_outputs.projected_day_kwh = format_kwh((realtime_power_w * 24.0) / 1000.0);
    g_outputs.saved_heat_day_kwh = format_kwh((saved_heat_power_w * 24.0) / 1000.0);
    g_outputs.saved_heat_month_kwh = format_kwh((saved_heat_power_w * 24.0 * 30.0) / 1000.0);
    g_outputs.hourly_average_power_w = format_watts(max_hour_avg_w);
    g_outputs.monthly_consumption_kwh = format_kwh(g_month_energy_wh / 1000.0);
    g_outputs.heat_recovery_efficiency_percent = String(lround(efficiency_percent));

    refresh_power_chart(current_hour_avg_w);
}

const EnergyPageOutputs &energy_page_get_outputs()
{
    return g_outputs;
}