#include "ventilation_frost_control_module.h"

#include <stdlib.h>

namespace {

constexpr float kFortluftThrottleOnC = 2.0f;
constexpr float kSupplyThrottleFullC = 2.0f;
constexpr float kSupplyThrottleStopC = -20.0f;
constexpr float kAussenluftShutdownC = -20.0f;
constexpr uint32_t kShutdownDurationMs = 10U * 60U * 1000U;
constexpr uint32_t kFanCommandMinIntervalMs = 1000U;
constexpr int kMinReliableFanPercent = 15;
constexpr int kVentLevelOff = 0;
constexpr int kVentLevelNight = 1;
constexpr int kVentLevelEco = 2;
constexpr int kVentLevelNorm = 3;
constexpr int kVentLevelBoost = 4;
constexpr int kVentLevelParty = 5;
constexpr int kVentLevelAuto = 100;

bool g_shutdown_active = false;
uint32_t g_shutdown_until_ms = 0;
uint32_t g_last_command_attempt_ms = 0;
int g_last_sent_supply_percent = -1;
int g_last_sent_exhaust_percent = -1;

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

bool try_parse_temperature(const String &value, float &out)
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

int apply_min_reliable_percent(int value)
{
    value = clamp_percent(value);
    if (value > 0 && value < kMinReliableFanPercent) {
        return kMinReliableFanPercent;
    }
    return value;
}

int throttled_supply_percent_by_supply_temp(int requested_supply_percent, float supply_temp_c)
{
    if (requested_supply_percent <= 0) {
        return 0;
    }

    if (supply_temp_c <= kSupplyThrottleStopC) {
        return 0;
    }

    if (supply_temp_c >= kSupplyThrottleFullC) {
        return requested_supply_percent;
    }

    float ratio = (supply_temp_c - kSupplyThrottleStopC) / (kSupplyThrottleFullC - kSupplyThrottleStopC);
    if (ratio < 0.0f) {
        ratio = 0.0f;
    } else if (ratio > 1.0f) {
        ratio = 1.0f;
    }

    int throttled = static_cast<int>(requested_supply_percent * ratio + 0.5f);
    return clamp_percent(throttled);
}

void update_shutdown_state(uint32_t now_ms, bool outside_temp_valid, float outside_temp_c)
{
    if (g_shutdown_active) {
        if (now_ms < g_shutdown_until_ms) {
            return;
        }

        g_shutdown_active = false;
    }

    if (outside_temp_valid && outside_temp_c <= kAussenluftShutdownC) {
        g_shutdown_active = true;
        g_shutdown_until_ms = now_ms + kShutdownDurationMs;
    }
}

void send_fan_commands_if_needed(
    IntercomModule &intercom,
    uint32_t now_ms,
    int supply_percent,
    int exhaust_percent)
{
    if ((now_ms - g_last_command_attempt_ms) < kFanCommandMinIntervalMs) {
        return;
    }

    g_last_command_attempt_ms = now_ms;

    if (supply_percent != g_last_sent_supply_percent) {
        if (intercom.set_supply_fan_percent(supply_percent)) {
            g_last_sent_supply_percent = supply_percent;
        }
    }

    if (exhaust_percent != g_last_sent_exhaust_percent) {
        if (intercom.set_exhaust_fan_percent(exhaust_percent)) {
            g_last_sent_exhaust_percent = exhaust_percent;
        }
    }
}

} // namespace

void ventilation_frost_control_module_init()
{
    g_shutdown_active = false;
    g_shutdown_until_ms = 0;
    g_last_command_attempt_ms = 0;
    g_last_sent_supply_percent = -1;
    g_last_sent_exhaust_percent = -1;
}

void ventilation_frost_control_module_tick(
    IntercomModule &intercom,
    uint32_t now_ms,
    const String &outside_temp_text,
    const String &exhaust_temp_text,
    const String &supply_temp_text,
    int requested_supply_percent,
    int selected_ventilation_level,
    int &applied_supply_percent,
    int &applied_exhaust_percent)
{
    requested_supply_percent = clamp_percent(requested_supply_percent);

    float outside_temp_c = 0.0f;
    float exhaust_temp_c = 0.0f;
    float supply_temp_c = 0.0f;
    bool outside_temp_valid = try_parse_temperature(outside_temp_text, outside_temp_c);
    bool exhaust_temp_valid = try_parse_temperature(exhaust_temp_text, exhaust_temp_c);
    bool supply_temp_valid = try_parse_temperature(supply_temp_text, supply_temp_c);

    update_shutdown_state(now_ms, outside_temp_valid, outside_temp_c);

    applied_supply_percent = requested_supply_percent;
    bool frost_mode_active = g_shutdown_active || (exhaust_temp_valid && exhaust_temp_c <= kFortluftThrottleOnC);

    switch (selected_ventilation_level) {
        case kVentLevelOff:
            applied_supply_percent = 0;
            applied_exhaust_percent = 0;
            break;
        case kVentLevelNight:
            applied_exhaust_percent = requested_supply_percent;
            break;
        case kVentLevelEco:
        case kVentLevelNorm:
        case kVentLevelBoost:
        case kVentLevelParty:
        case kVentLevelAuto:
        default:
            applied_exhaust_percent = requested_supply_percent - 5;
            break;
    }

    if (selected_ventilation_level == kVentLevelOff) {
        // Keep both fans fully off for "Aus".
        applied_supply_percent = 0;
        applied_exhaust_percent = 0;
    } else if (g_shutdown_active) {
        applied_supply_percent = 0;
    } else if (exhaust_temp_valid && exhaust_temp_c <= kFortluftThrottleOnC && supply_temp_valid) {
        applied_supply_percent = throttled_supply_percent_by_supply_temp(requested_supply_percent, supply_temp_c);
    }

    if (!g_shutdown_active && !frost_mode_active) {
        applied_supply_percent = apply_min_reliable_percent(applied_supply_percent);
    }
    applied_exhaust_percent = apply_min_reliable_percent(applied_exhaust_percent);

    send_fan_commands_if_needed(intercom, now_ms, applied_supply_percent, applied_exhaust_percent);
}
