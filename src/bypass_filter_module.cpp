#include "bypass_filter_module.h"

#include <Preferences.h>
#include <time.h>

#include "log_page.h"
#include "ui/screens.h"

namespace {

BypassFilterState g_state = {
    "GESCHLOSSEN",
    "120",
    "68",
    "0",
    "2026-07-01",
    false,
    BypassMode::Auto
};

BypassCommandHandler g_stop_handler = nullptr;
BypassCommandHandler g_close_handler = nullptr;
BypassCommandHandler g_open_handler = nullptr;

constexpr const char *kPrefsNamespace = "hvac_state";
constexpr const char *kPrefsFilterRemainingDaysKey = "bf_rem_days";
constexpr const char *kPrefsOperatingSecondsKey = "bf_op_sec";
constexpr const char *kPrefsFilterSecondsKey = "bf_filter_sec";
constexpr const char *kPrefsLastResetKey = "bf_last_reset";

constexpr uint16_t kFilterLifetimeDays = 180;
constexpr uint32_t kSecondsPerHour = 3600;
constexpr uint32_t kSecondsPerDay = 86400;

enum class PendingMoveTarget : uint8_t {
    None = 0,
    Open,
    Closed
};

PendingMoveTarget g_pending_move_target = PendingMoveTarget::None;
uint32_t g_pending_move_started_ms = 0;
bool g_pending_move_active = false;

// Ohne Positionsrueckmeldung ist die Klappenlage beim Start unbekannt; eine
// Referenzfahrt beim ersten Tick faehrt sie aktiv in die Soll-Endlage.
bool g_startup_homing_pending = true;

float g_auto_room_temp_c = 21.0f;
float g_auto_outside_temp_c = 10.0f;
float g_auto_room_target_c = 21.0f;
float g_auto_exhaust_temp_c = 10.0f;
bool g_auto_inputs_valid = false;
uint32_t g_last_auto_eval_ms = 0;
bool g_frost_active = false;

bool g_callbacks_registered = false;
uint32_t g_last_ui_sync_ms = 0;
uint32_t g_last_runtime_tick_ms = 0;
uint32_t g_runtime_carry_ms = 0;
uint32_t g_operating_seconds_total = 0;
uint32_t g_filter_seconds_since_reset = 0;
uint32_t g_last_saved_operating_hours = 0;
uint16_t g_last_saved_remaining_days = kFilterLifetimeDays;

constexpr uint32_t kUiSyncIntervalMs = 250;
constexpr uint32_t kBypassFullMovementMs = 150000;
constexpr uint32_t kBypassSafeStopMs = 200000;
constexpr uint32_t kAutoEvalIntervalMs = 1000;

constexpr float kAutoRoomAboveTargetDeltaC = 0.5f;
constexpr float kAutoOutsideCoolerDeltaC = 2.0f;
constexpr float kAutoRoomBelowTargetDeltaC = 0.5f;
constexpr float kAutoFrostProtectionOnC = 2.0f;
constexpr float kAutoFrostProtectionOffC = 3.0f;

bool is_frost_active()
{
    return g_auto_inputs_valid && g_frost_active;
}

uint16_t clamp_remaining_days(int days)
{
    if (days < 0) {
        return 0;
    }
    if (days > static_cast<int>(kFilterLifetimeDays)) {
        return kFilterLifetimeDays;
    }
    return static_cast<uint16_t>(days);
}

uint8_t percent_from_remaining_days(uint16_t remaining_days)
{
    uint32_t scaled = static_cast<uint32_t>(remaining_days) * 100U;
    uint32_t rounded = (scaled + (kFilterLifetimeDays / 2U)) / static_cast<uint32_t>(kFilterLifetimeDays);
    if (rounded > 100U) {
        rounded = 100U;
    }
    return static_cast<uint8_t>(rounded);
}

void save_filter_runtime_state_to_flash()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, false)) {
        return;
    }

    prefs.putUInt(kPrefsOperatingSecondsKey, g_operating_seconds_total);
    prefs.putUInt(kPrefsFilterSecondsKey, g_filter_seconds_since_reset);
    prefs.putUInt(kPrefsFilterRemainingDaysKey, static_cast<uint32_t>(g_last_saved_remaining_days));
    prefs.putString(kPrefsLastResetKey, g_state.last_filter_reset);
    prefs.end();
}

void refresh_runtime_derived_texts()
{
    uint32_t elapsed_days = g_filter_seconds_since_reset / kSecondsPerDay;
    uint16_t remaining_days = 0;
    if (elapsed_days >= kFilterLifetimeDays) {
        remaining_days = 0;
    } else {
        remaining_days = static_cast<uint16_t>(kFilterLifetimeDays - elapsed_days);
    }

    uint8_t percent = percent_from_remaining_days(remaining_days);
    uint32_t operating_hours = g_operating_seconds_total / kSecondsPerHour;

    g_state.filter_life_days = String(static_cast<unsigned int>(remaining_days));
    g_state.filter_life_percent = String(static_cast<unsigned int>(percent));
    g_state.working_hours = String(static_cast<unsigned long>(operating_hours));
}

void load_filter_runtime_state_from_flash()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, true)) {
        g_operating_seconds_total = 0;
        g_filter_seconds_since_reset = 0;
        return;
    }

    g_operating_seconds_total = prefs.getUInt(kPrefsOperatingSecondsKey, 0);
    g_filter_seconds_since_reset = prefs.getUInt(kPrefsFilterSecondsKey, 0);

    uint16_t stored_remaining_days = clamp_remaining_days(static_cast<int>(prefs.getUInt(kPrefsFilterRemainingDaysKey, kFilterLifetimeDays)));
    String stored_reset = prefs.getString(kPrefsLastResetKey, g_state.last_filter_reset);
    prefs.end();

    if (g_filter_seconds_since_reset == 0 && stored_remaining_days < kFilterLifetimeDays) {
        uint32_t consumed_days = static_cast<uint32_t>(kFilterLifetimeDays - stored_remaining_days);
        g_filter_seconds_since_reset = consumed_days * kSecondsPerDay;
    }

    g_state.last_filter_reset = stored_reset;
    refresh_runtime_derived_texts();

    g_last_saved_operating_hours = g_operating_seconds_total / kSecondsPerHour;
    g_last_saved_remaining_days = clamp_remaining_days(g_state.filter_life_days.toInt());
}

void maybe_persist_runtime_progress()
{
    uint32_t operating_hours = g_operating_seconds_total / kSecondsPerHour;
    uint16_t remaining_days = clamp_remaining_days(g_state.filter_life_days.toInt());

    if (operating_hours == g_last_saved_operating_hours && remaining_days == g_last_saved_remaining_days) {
        return;
    }

    g_last_saved_operating_hours = operating_hours;
    g_last_saved_remaining_days = remaining_days;
    save_filter_runtime_state_to_flash();
}

void update_operating_runtime(uint32_t now_ms)
{
    if (g_last_runtime_tick_ms == 0) {
        g_last_runtime_tick_ms = now_ms;
        return;
    }

    uint32_t delta_ms = now_ms - g_last_runtime_tick_ms;
    g_last_runtime_tick_ms = now_ms;

    g_runtime_carry_ms += delta_ms;
    uint32_t elapsed_seconds = g_runtime_carry_ms / 1000U;
    g_runtime_carry_ms %= 1000U;

    if (elapsed_seconds == 0) {
        return;
    }

    g_operating_seconds_total += elapsed_seconds;
    g_filter_seconds_since_reset += elapsed_seconds;

    refresh_runtime_derived_texts();
    maybe_persist_runtime_progress();
}

void update_frost_state_from_exhaust_temp()
{
    bool previous_frost_active = g_frost_active;

    if (!g_auto_inputs_valid) {
        g_frost_active = false;
    } else if (!g_frost_active && g_auto_exhaust_temp_c <= kAutoFrostProtectionOnC) {
        g_frost_active = true;
    } else if (g_frost_active && g_auto_exhaust_temp_c >= kAutoFrostProtectionOffC) {
        g_frost_active = false;
    }

    if (g_frost_active != previous_frost_active) {
        log_page_add(g_frost_active ? "Frostschutz aktiviert (Abluft-Temperatur niedrig)." : "Frostschutz deaktiviert.");
    }
}

String normalize_bypass_status_text(const String &status_text)
{
    if (status_text.isEmpty()) {
        return String("GESCHLOSSEN");
    }

    String normalized = status_text;
    normalized.toLowerCase();

    if (normalized == "offen" || normalized == "ein") {
        return String("OFFEN");
    }

    if (normalized == "geschlossen" || normalized == "zu" || normalized == "aus") {
        return String("GESCHLOSSEN");
    }

    if (normalized == "oeffnet" || normalized == "öffnet") {
        return String("ÖFFNET");
    }

    if (normalized == "schliesse" || normalized == "schliesst" || normalized == "schließt") {
        return String("SCHLIESSE");
    }

    return status_text;
}

bool is_bypass_moving(const String &status_text)
{
    if (status_text.isEmpty()) {
        return false;
    }

    String normalized = status_text;
    normalized.toLowerCase();

    if (normalized == "offen" || normalized == "geschlossen") {
        return false;
    }

    return true;
}

void refresh_bypass_motion_flag()
{
    g_state.bypass_moving = is_bypass_moving(g_state.status_bypass);
}

void set_bypass_status_text(const String &new_status)
{
    if (new_status != g_state.status_bypass) {
        log_page_add("Bypassklappe: " + new_status);
    }
    g_state.status_bypass = new_status;
}

void start_pending_move(PendingMoveTarget target, uint32_t now_ms)
{
    g_pending_move_target = target;
    g_pending_move_started_ms = now_ms;
    g_pending_move_active = true;
}

void clear_pending_move()
{
    g_pending_move_target = PendingMoveTarget::None;
    g_pending_move_started_ms = 0;
    g_pending_move_active = false;
}

bool command_stop_if_available()
{
    if (g_stop_handler == nullptr) {
        return true;
    }
    return g_stop_handler();
}

bool command_open_if_available()
{
    if (g_open_handler == nullptr) {
        return true;
    }
    return g_open_handler();
}

bool command_close_if_available()
{
    if (g_close_handler == nullptr) {
        return true;
    }
    return g_close_handler();
}

bool is_stable_position(PendingMoveTarget target)
{
    if (target == PendingMoveTarget::Open) {
        return g_state.status_bypass == "OFFEN";
    }
    if (target == PendingMoveTarget::Closed) {
        return g_state.status_bypass == "GESCHLOSSEN";
    }
    return true;
}

PendingMoveTarget evaluate_auto_target()
{
    if (!g_auto_inputs_valid) {
        return PendingMoveTarget::None;
    }

    if (is_frost_active()) {
        return PendingMoveTarget::Closed;
    }

    bool room_needs_cooling = g_auto_room_temp_c >= (g_auto_room_target_c + kAutoRoomAboveTargetDeltaC);
    bool outside_can_cool = g_auto_outside_temp_c <= (g_auto_room_temp_c - kAutoOutsideCoolerDeltaC);
    if (room_needs_cooling && outside_can_cool) {
        return PendingMoveTarget::Open;
    }

    bool room_no_cooling_demand = g_auto_room_temp_c <= (g_auto_room_target_c - kAutoRoomBelowTargetDeltaC);
    bool outside_too_warm = g_auto_outside_temp_c >= g_auto_room_temp_c;
    if (room_no_cooling_demand || outside_too_warm) {
        return PendingMoveTarget::Closed;
    }

    return PendingMoveTarget::None;
}

void start_move_to_target(PendingMoveTarget target, uint32_t now_ms)
{
    bool cmd_ok = true;

    if (target == PendingMoveTarget::Open) {
        cmd_ok = command_open_if_available();
        set_bypass_status_text(cmd_ok ? "ÖFFNET" : "GESCHLOSSEN");
    } else if (target == PendingMoveTarget::Closed) {
        cmd_ok = command_close_if_available();
        set_bypass_status_text(cmd_ok ? "SCHLIESSE" : "GESCHLOSSEN");
    }

    if (cmd_ok) {
        start_pending_move(target, now_ms);
    } else {
        clear_pending_move();
    }

    refresh_bypass_motion_flag();
}

void apply_auto_control(uint32_t now_ms, bool force_now)
{
    if (g_state.mode != BypassMode::Auto) {
        return;
    }

    if (!force_now && (now_ms - g_last_auto_eval_ms) < kAutoEvalIntervalMs) {
        return;
    }
    g_last_auto_eval_ms = now_ms;

    PendingMoveTarget desired = evaluate_auto_target();
    if (desired == PendingMoveTarget::None) {
        return;
    }

    if (g_pending_move_active && g_pending_move_target == desired) {
        return;
    }

    if (!g_pending_move_active && is_stable_position(desired)) {
        return;
    }

    if (g_pending_move_active && g_pending_move_target != desired) {
        if (!command_stop_if_available()) {
            set_bypass_status_text("GESCHLOSSEN");
            refresh_bypass_motion_flag();
            return;
        }
        clear_pending_move();
    }

    start_move_to_target(desired, now_ms);
}

void perform_startup_homing(uint32_t now_ms)
{
    PendingMoveTarget target = PendingMoveTarget::Closed; // sichere Referenzlage ohne Positionssensor

    if (g_state.mode == BypassMode::ManualOpen) {
        target = PendingMoveTarget::Open;
    } else if (g_state.mode == BypassMode::Auto && g_auto_inputs_valid) {
        PendingMoveTarget desired = evaluate_auto_target();
        if (desired != PendingMoveTarget::None) {
            target = desired;
        }
    }

    // Angenommenen Status verwerfen und aktiv in die Endlage fahren.
    g_last_auto_eval_ms = now_ms;
    log_page_add(target == PendingMoveTarget::Open
        ? "Bypass-Referenzfahrt: fahre auf OFFEN."
        : "Bypass-Referenzfahrt: fahre auf GESCHLOSSEN.");
    start_move_to_target(target, now_ms);
}

void process_pending_move(uint32_t now_ms)
{
    if (!g_pending_move_active) {
        return;
    }

    uint32_t elapsed_ms = now_ms - g_pending_move_started_ms;
    if (elapsed_ms < kBypassSafeStopMs) {
        return;
    }

    bool stop_ok = true;
    if (g_stop_handler != nullptr) {
        stop_ok = g_stop_handler();
    }

    if (!stop_ok) {
        set_bypass_status_text("GESCHLOSSEN");
        refresh_bypass_motion_flag();
        clear_pending_move();
        return;
    }

    if (g_pending_move_target == PendingMoveTarget::Open) {
        set_bypass_status_text("OFFEN");
    } else if (g_pending_move_target == PendingMoveTarget::Closed) {
        set_bypass_status_text("GESCHLOSSEN");
    }

    // Die Klappe erreicht typischerweise nach ~150 s ihre Endlage,
    // wir senden den Stop erst nach 200 s als sichere Reserve.
    (void)kBypassFullMovementMs;
    refresh_bypass_motion_flag();
    clear_pending_move();
}

int parse_percent(const String &value)
{
    long parsed = value.toInt();
    if (parsed < 0) {
        parsed = 0;
    }
    if (parsed > 100) {
        parsed = 100;
    }
    return static_cast<int>(parsed);
}

int parse_days(const String &value)
{
    long parsed = value.toInt();
    if (parsed < 0) {
        parsed = 0;
    }
    if (parsed > 9999) {
        parsed = 9999;
    }
    return static_cast<int>(parsed);
}

void set_checked_if_needed(lv_obj_t *obj, bool checked)
{
    if (obj == nullptr) {
        return;
    }

    if (checked) {
        if (!lv_obj_has_state(obj, LV_STATE_CHECKED)) {
            lv_obj_add_state(obj, LV_STATE_CHECKED);
        }
    } else {
        if (lv_obj_has_state(obj, LV_STATE_CHECKED)) {
            lv_obj_clear_state(obj, LV_STATE_CHECKED);
        }
    }
}

void sync_mode_buttons_to_state()
{
    set_checked_if_needed(objects.btn_bypass_auto, g_state.mode == BypassMode::Auto);
    set_checked_if_needed(objects.btn_bypass_manual_off, g_state.mode == BypassMode::ManualClosed);
    set_checked_if_needed(objects.btn_bypass_manual_on, g_state.mode == BypassMode::ManualOpen);
}

void sync_filter_visuals_to_state()
{
    int percent = parse_percent(g_state.filter_life_percent);
    int days = parse_days(g_state.filter_life_days);

    if (objects.bar_filter_life != nullptr) {
        lv_bar_set_value(objects.bar_filter_life, percent, LV_ANIM_OFF);
    }

    if (objects.indicator_filter != nullptr) {
        bool warning_active = (percent <= 20) || (days <= 14);

        static bool s_previous_filter_warning_active = false;
        if (warning_active != s_previous_filter_warning_active) {
            s_previous_filter_warning_active = warning_active;
            log_page_add(warning_active ? "Filterwarnung aktiv (Restlaufzeit niedrig)." : "Filterwarnung zurueckgesetzt.");
        }

        if (warning_active) {
            lv_obj_clear_state(objects.indicator_filter, LV_STATE_DISABLED);
        } else {
            lv_obj_add_state(objects.indicator_filter, LV_STATE_DISABLED);
        }
    }
}

void sync_freeze_indicator_to_state()
{
    if (objects.indicator_freeze == nullptr) {
        return;
    }

    if (g_frost_active) {
        lv_obj_clear_state(objects.indicator_freeze, LV_STATE_DISABLED);
    } else {
        lv_obj_add_state(objects.indicator_freeze, LV_STATE_DISABLED);
    }
}

String current_date_yyyy_mm_dd()
{
    time_t now = time(nullptr);
    struct tm timeinfo;
    if (now <= 0 || localtime_r(&now, &timeinfo) == nullptr) {
        return String("1970-01-01");
    }

    char date_text[11];
    strftime(date_text, sizeof(date_text), "%Y-%m-%d", &timeinfo);
    return String(date_text);
}

void register_page_callbacks_if_needed()
{
    if (g_callbacks_registered) {
        return;
    }

    if (objects.btn_bypass_auto != nullptr) {
        lv_obj_add_event_cb(
            objects.btn_bypass_auto,
            [](lv_event_t *e) {
                if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
                    return;
                }
                bypass_filter_module_set_mode(BypassMode::Auto);
            },
            LV_EVENT_CLICKED,
            nullptr);
    }

    if (objects.btn_bypass_manual_off != nullptr) {
        lv_obj_add_event_cb(
            objects.btn_bypass_manual_off,
            [](lv_event_t *e) {
                if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
                    return;
                }
                bypass_filter_module_set_mode(BypassMode::ManualClosed);
            },
            LV_EVENT_CLICKED,
            nullptr);
    }

    if (objects.btn_bypass_manual_on != nullptr) {
        lv_obj_add_event_cb(
            objects.btn_bypass_manual_on,
            [](lv_event_t *e) {
                if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
                    return;
                }
                bypass_filter_module_set_mode(BypassMode::ManualOpen);
            },
            LV_EVENT_CLICKED,
            nullptr);
    }

    if (objects.btn_filter_reset != nullptr) {
        lv_obj_add_event_cb(
            objects.btn_filter_reset,
            [](lv_event_t *e) {
                if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
                    return;
                }
                bypass_filter_module_reset_filter_life();
            },
            LV_EVENT_CLICKED,
            nullptr);
    }

    g_callbacks_registered = true;
}

} // namespace

void bypass_filter_module_init()
{
    g_state.status_bypass = "GESCHLOSSEN";
    g_state.filter_life_days = String(static_cast<unsigned int>(kFilterLifetimeDays));
    g_state.filter_life_percent = "100";
    g_state.working_hours = "0";
    g_state.last_filter_reset = "2026-07-01";
    g_state.mode = BypassMode::Auto;
    refresh_bypass_motion_flag();
    clear_pending_move();
    g_last_runtime_tick_ms = 0;
    g_runtime_carry_ms = 0;
    load_filter_runtime_state_from_flash();
    g_auto_inputs_valid = false;
    g_last_auto_eval_ms = 0;
    g_callbacks_registered = false;
    g_last_ui_sync_ms = 0;
    g_startup_homing_pending = true;
}

void bypass_filter_module_tick(uint32_t now_ms)
{
    register_page_callbacks_if_needed();

    if (g_startup_homing_pending) {
        g_startup_homing_pending = false;
        perform_startup_homing(now_ms);
    }

    update_operating_runtime(now_ms);
    sync_freeze_indicator_to_state();
    apply_auto_control(now_ms, false);
    process_pending_move(now_ms);

    if ((now_ms - g_last_ui_sync_ms) < kUiSyncIntervalMs) {
        return;
    }
    g_last_ui_sync_ms = now_ms;

    sync_mode_buttons_to_state();
    sync_filter_visuals_to_state();
}

void bypass_filter_module_set_command_handlers(
    BypassCommandHandler stop_handler,
    BypassCommandHandler close_handler,
    BypassCommandHandler open_handler)
{
    g_stop_handler = stop_handler;
    g_close_handler = close_handler;
    g_open_handler = open_handler;
}

void bypass_filter_module_set_mode(BypassMode mode)
{
    BypassMode previous_mode = g_state.mode;
    g_state.mode = mode;
    uint32_t now_ms = millis();

    if (mode != previous_mode) {
        const char *mode_name = (mode == BypassMode::Auto) ? "Automatik"
            : (mode == BypassMode::ManualClosed) ? "Manuell Zu" : "Manuell Auf";
        log_page_add("Bypass-Modus geaendert: " + String(mode_name));
    }

    bool cmd_ok = true;
    switch (mode) {
        case BypassMode::Auto:
            apply_auto_control(now_ms, true);
            break;
        case BypassMode::ManualClosed:
            start_move_to_target(PendingMoveTarget::Closed, now_ms);
            break;
        case BypassMode::ManualOpen:
            start_move_to_target(PendingMoveTarget::Open, now_ms);
            break;
        default:
            set_bypass_status_text("GESCHLOSSEN");
            clear_pending_move();
            break;
    }

    (void)cmd_ok;
    refresh_bypass_motion_flag();
    sync_mode_buttons_to_state();
}

void bypass_filter_module_set_auto_inputs(float room_temp_c, float outside_temp_c, float room_target_c, float exhaust_temp_c)
{
    g_auto_room_temp_c = room_temp_c;
    g_auto_outside_temp_c = outside_temp_c;
    g_auto_room_target_c = room_target_c;
    g_auto_exhaust_temp_c = exhaust_temp_c;
    g_auto_inputs_valid = true;
    update_frost_state_from_exhaust_temp();

    if (g_frost_active && g_state.mode != BypassMode::Auto) {
        bypass_filter_module_set_mode(BypassMode::Auto);
    }
}

void bypass_filter_module_invalidate_auto_inputs()
{
    g_auto_inputs_valid = false;
    g_frost_active = false;
}

void bypass_filter_module_reset_filter_life()
{
    g_filter_seconds_since_reset = 0;
    g_runtime_carry_ms = 0;
    refresh_runtime_derived_texts();
    g_state.last_filter_reset = current_date_yyyy_mm_dd();
    g_last_saved_remaining_days = clamp_remaining_days(g_state.filter_life_days.toInt());
    g_last_saved_operating_hours = g_operating_seconds_total / kSecondsPerHour;
    save_filter_runtime_state_to_flash();
    sync_filter_visuals_to_state();
}

void bypass_filter_module_set_status_bypass(const String &status_text)
{
    g_state.status_bypass = normalize_bypass_status_text(status_text);
    refresh_bypass_motion_flag();
}

void bypass_filter_module_set_filter_life_days(const String &days_text)
{
    uint16_t remaining_days = clamp_remaining_days(days_text.toInt());
    uint32_t consumed_days = static_cast<uint32_t>(kFilterLifetimeDays - remaining_days);
    g_filter_seconds_since_reset = consumed_days * kSecondsPerDay;
    refresh_runtime_derived_texts();
    g_last_saved_remaining_days = remaining_days;
    save_filter_runtime_state_to_flash();
}

void bypass_filter_module_set_filter_life_percent(const String &percent_text)
{
    g_state.filter_life_percent = percent_text;
}

void bypass_filter_module_set_last_filter_reset(const String &date_text)
{
    g_state.last_filter_reset = date_text;
    save_filter_runtime_state_to_flash();
}

const BypassFilterState &bypass_filter_module_get_state()
{
    return g_state;
}
