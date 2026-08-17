#include "timetable_page.h"

#include <Arduino.h>
#include <Preferences.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "gui_communication.h"
#include "ui/fonts.h"
#include "ui/ui.h"

namespace {

struct TimeWindow {
    uint8_t start_hour;
    uint8_t start_minute;
    uint8_t end_hour;
    uint8_t end_minute;
    uint8_t level;
    bool active;
};

enum ScheduleLevel : uint8_t {
    LEVEL_AUS = 0,
    LEVEL_NACHT = 1,
    LEVEL_ECO = 2,
    LEVEL_NORMAL = 3,
    LEVEL_BOOST = 4,
    LEVEL_PARTY = 5,
    LEVEL_AUTO = 6
};

constexpr uint8_t kDaysPerWeek = 7;
constexpr uint8_t kMaxWindowsPerDay = 8;
constexpr uint16_t kTimeSlotCount = 48;
constexpr uint8_t kScheduleStorageVersion = 1;
constexpr const char *kPrefsNamespace = "hvac_state";
constexpr const char *kPrefsScheduleKey = "tt_data";

struct PersistedTimeWindow {
    uint8_t start_hour;
    uint8_t start_minute;
    uint8_t end_hour;
    uint8_t end_minute;
    uint8_t level;
    uint8_t active;
};

struct PersistedScheduleData {
    uint8_t version;
    uint8_t selected_day;
    uint8_t window_count[kDaysPerWeek];
    PersistedTimeWindow windows[kDaysPerWeek][kMaxWindowsPerDay];
};

TimeWindow g_windows[kDaysPerWeek][kMaxWindowsPerDay] = {};
uint8_t g_window_count[kDaysPerWeek] = {0};
uint8_t g_selected_day = 0;
bool g_schedule_dirty = false;
bool g_timetable_tab_was_active = false;

const char *kDayNamesShort[kDaysPerWeek] = {"Mo", "Di", "Mi", "Do", "Fr", "Sa", "So"};
constexpr const char *kIconTrash = "u";
constexpr const char *kIconCopy = "0";
constexpr const char *kIconChevronDown = "v";

const char *kLevelOptions = "Aus (0%)\nNacht (15%)\nEco (25%)\nNormal (50%)\nBoost (85%)\nParty (100%)\nAuto (Luftqualitaet)";
char g_time_options[512] = {0};

const char *level_name_with_percent(uint8_t level)
{
    switch (level) {
        case LEVEL_AUS:
            return "Aus (0%)";
        case LEVEL_NACHT:
            return "Nacht (15%)";
        case LEVEL_ECO:
            return "Eco (25%)";
        case LEVEL_NORMAL:
            return "Normal (50%)";
        case LEVEL_BOOST:
            return "Boost (85%)";
        case LEVEL_PARTY:
            return "Party (100%)";
        case LEVEL_AUTO:
            return "Auto (Luftqualitaet)";
        default:
            return "Eco (25%)";
    }
}

uint16_t time_to_slot(uint8_t hour, uint8_t minute)
{
    uint16_t total_min = static_cast<uint16_t>(hour) * 60U + static_cast<uint16_t>(minute);
    uint16_t slot = static_cast<uint16_t>(total_min / 30U);
    if (slot >= kTimeSlotCount) {
        slot = static_cast<uint16_t>(kTimeSlotCount - 1U);
    }
    return slot;
}

void slot_to_time(uint16_t slot, uint8_t &hour, uint8_t &minute)
{
    if (slot >= kTimeSlotCount) {
        slot = static_cast<uint16_t>(kTimeSlotCount - 1U);
    }

    uint16_t total_min = static_cast<uint16_t>(slot * 30U);
    hour = static_cast<uint8_t>(total_min / 60U);
    minute = static_cast<uint8_t>(total_min % 60U);
}

void update_window_from_slots(TimeWindow &window, uint16_t start_slot, uint16_t end_slot)
{
    if (end_slot <= start_slot) {
        end_slot = static_cast<uint16_t>((start_slot < (kTimeSlotCount - 1U)) ? (start_slot + 1U) : (kTimeSlotCount - 1U));
    }

    slot_to_time(start_slot, window.start_hour, window.start_minute);
    slot_to_time(end_slot, window.end_hour, window.end_minute);
}

uint16_t window_start_slot(const TimeWindow &window)
{
    return time_to_slot(window.start_hour, window.start_minute);
}

uint16_t window_end_slot(const TimeWindow &window)
{
    return time_to_slot(window.end_hour, window.end_minute);
}

void sort_day_windows_by_start(uint8_t day)
{
    if (day >= kDaysPerWeek) {
        return;
    }

    uint8_t count = g_window_count[day];
    for (uint8_t i = 0; i < count; ++i) {
        for (uint8_t j = static_cast<uint8_t>(i + 1U); j < count; ++j) {
            uint16_t start_i = window_start_slot(g_windows[day][i]);
            uint16_t start_j = window_start_slot(g_windows[day][j]);

            if (start_j < start_i) {
                TimeWindow tmp = g_windows[day][i];
                g_windows[day][i] = g_windows[day][j];
                g_windows[day][j] = tmp;
            }
        }
    }
}

void normalize_day_windows(uint8_t day)
{
    if (day >= kDaysPerWeek) {
        return;
    }

    sort_day_windows_by_start(day);

    uint8_t write_index = 0;
    uint16_t previous_end = 0;
    uint8_t count = g_window_count[day];

    for (uint8_t i = 0; i < count; ++i) {
        TimeWindow w = g_windows[day][i];

        uint16_t start_slot = window_start_slot(w);
        uint16_t end_slot = window_end_slot(w);
        if (end_slot <= start_slot) {
            end_slot = static_cast<uint16_t>((start_slot < (kTimeSlotCount - 1U)) ? (start_slot + 1U) : (kTimeSlotCount - 1U));
        }

        if (start_slot < previous_end) {
            start_slot = previous_end;
        }

        if (start_slot >= (kTimeSlotCount - 1U)) {
            break;
        }

        if (end_slot <= start_slot) {
            end_slot = static_cast<uint16_t>(start_slot + 1U);
        }

        if (end_slot > (kTimeSlotCount - 1U)) {
            end_slot = static_cast<uint16_t>(kTimeSlotCount - 1U);
        }

        if (end_slot <= start_slot) {
            break;
        }

        update_window_from_slots(w, start_slot, end_slot);
        g_windows[day][write_index] = w;
        write_index++;
        previous_end = end_slot;
    }

    g_window_count[day] = write_index;
}

void build_time_options()
{
    g_time_options[0] = '\0';

    size_t offset = 0;
    for (uint16_t slot = 0; slot < kTimeSlotCount; ++slot) {
        uint8_t hour = 0;
        uint8_t minute = 0;
        slot_to_time(slot, hour, minute);

        char line[8];
        int written = snprintf(line, sizeof(line), "%02u:%02u", static_cast<unsigned>(hour), static_cast<unsigned>(minute));
        if (written <= 0) {
            continue;
        }

        size_t len = static_cast<size_t>(written);
        if ((offset + len + 2U) >= sizeof(g_time_options)) {
            break;
        }

        memcpy(&g_time_options[offset], line, len);
        offset += len;

        if (slot < (kTimeSlotCount - 1U)) {
            g_time_options[offset++] = '\n';
        }
        g_time_options[offset] = '\0';
    }
}

bool is_valid_window(const TimeWindow &window)
{
    if (window.start_hour > 23 || window.end_hour > 23) {
        return false;
    }

    if (window.start_minute > 59 || window.end_minute > 59) {
        return false;
    }

    if (window.level > LEVEL_AUTO) {
        return false;
    }

    uint16_t start_slot = time_to_slot(window.start_hour, window.start_minute);
    uint16_t end_slot = time_to_slot(window.end_hour, window.end_minute);
    return end_slot > start_slot;
}

void save_schedule_to_flash()
{
    PersistedScheduleData data = {};
    data.version = kScheduleStorageVersion;
    // Ausgewählten Wochentag bewusst nicht persistent halten.
    data.selected_day = 0;

    for (uint8_t day = 0; day < kDaysPerWeek; ++day) {
        uint8_t count = g_window_count[day];
        if (count > kMaxWindowsPerDay) {
            count = kMaxWindowsPerDay;
        }

        data.window_count[day] = count;
        for (uint8_t i = 0; i < count; ++i) {
            const TimeWindow &src = g_windows[day][i];
            PersistedTimeWindow &dst = data.windows[day][i];
            dst.start_hour = src.start_hour;
            dst.start_minute = src.start_minute;
            dst.end_hour = src.end_hour;
            dst.end_minute = src.end_minute;
            dst.level = src.level;
            dst.active = src.active ? 1U : 0U;
        }
    }

    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, false)) {
        return;
    }

    prefs.putBytes(kPrefsScheduleKey, &data, sizeof(data));
    prefs.end();
}

void mark_schedule_dirty()
{
    g_schedule_dirty = true;
}

bool load_schedule_from_flash()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, true)) {
        return false;
    }

    PersistedScheduleData data = {};
    size_t read_bytes = prefs.getBytes(kPrefsScheduleKey, &data, sizeof(data));
    prefs.end();

    if (read_bytes != sizeof(data) || data.version != kScheduleStorageVersion) {
        return false;
    }

    // Nach Neustart immer auf Montag starten.
    uint8_t loaded_selected_day = 0;

    for (uint8_t day = 0; day < kDaysPerWeek; ++day) {
        g_window_count[day] = 0;

        uint8_t count = data.window_count[day];
        if (count > kMaxWindowsPerDay) {
            return false;
        }

        for (uint8_t i = 0; i < count; ++i) {
            const PersistedTimeWindow &src = data.windows[day][i];
            TimeWindow dst = {
                src.start_hour,
                src.start_minute,
                src.end_hour,
                src.end_minute,
                src.level,
                src.active != 0U
            };

            if (!is_valid_window(dst)) {
                return false;
            }

            g_windows[day][g_window_count[day]] = dst;
            g_window_count[day]++;
        }

        normalize_day_windows(day);
    }

    g_selected_day = loaded_selected_day;
    return true;
}

void style_compact_dropdown(lv_obj_t *dd, lv_coord_t width)
{
    lv_obj_set_size(dd, width, 36);
    lv_dropdown_set_symbol(dd, "");
    lv_obj_set_style_text_font(dd, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(dd, lv_color_hex(0xb8f2ff), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(dd, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(dd, lv_color_hex(0x12213a), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(dd, lv_color_hex(0x294265), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(dd, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(dd, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(dd, 9, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(dd, 9, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(dd, 6, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(dd, 6, LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_obj_set_style_text_font(dd, &ui_font_robotmono_12, LV_PART_SELECTED | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(dd, lv_color_hex(0xc8f4ff), LV_PART_SELECTED | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(dd, lv_color_hex(0x071022), LV_PART_SELECTED | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(dd, lv_color_hex(0x2b68bf), LV_PART_SELECTED | LV_STATE_CHECKED);

    lv_obj_t *arrow = lv_label_create(dd);
    lv_obj_align(arrow, LV_ALIGN_RIGHT_MID, -8, 0);
    lv_obj_set_style_text_font(arrow, &ui_font_icon_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(arrow, lv_color_hex(0x63dcff), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text_static(arrow, kIconChevronDown);
}

void delete_window(uint8_t day, uint8_t index)
{
    if (day >= kDaysPerWeek || index >= g_window_count[day]) {
        return;
    }

    uint8_t count_local = g_window_count[day];
    for (uint8_t pos = index; (pos + 1U) < count_local; ++pos) {
        g_windows[day][pos] = g_windows[day][pos + 1U];
    }
    g_window_count[day] = static_cast<uint8_t>(count_local - 1U);
}

lv_obj_t *resolve_button_obj(lv_obj_t *obj)
{
    lv_obj_t *cursor = obj;
    while (cursor != nullptr) {
        if (lv_obj_check_type(cursor, &lv_btn_class)) {
            return cursor;
        }
        cursor = lv_obj_get_parent(cursor);
    }
    return nullptr;
}

void update_menu_buttons_for_schedule()
{
    lv_obj_t *buttons[] = {
        objects.btn_change_view_ventilation,
        objects.btn_change_view_temperature,
        objects.btn_change_view_bypass_filter,
        objects.btn_change_view_energy,
        objects.btn_change_view_schedule,
        objects.btn_change_view_settings
    };

    lv_obj_t *schedule_btn = resolve_button_obj(objects.btn_change_view_schedule);

    for (lv_obj_t *ref : buttons) {
        lv_obj_t *btn = resolve_button_obj(ref);
        if (btn == nullptr) {
            continue;
        }

        if (btn == schedule_btn) {
            if (!lv_obj_has_state(btn, LV_STATE_CHECKED)) {
                lv_obj_add_state(btn, LV_STATE_CHECKED);
            }
        } else {
            if (lv_obj_has_state(btn, LV_STATE_CHECKED)) {
                lv_obj_clear_state(btn, LV_STATE_CHECKED);
            }
            if (lv_obj_has_state(btn, LV_STATE_FOCUSED)) {
                lv_obj_clear_state(btn, LV_STATE_FOCUSED);
            }
        }
    }
}

void add_window_for_day(uint8_t day_index, const TimeWindow &window)
{
    if (day_index >= kDaysPerWeek) {
        return;
    }

    if (g_window_count[day_index] >= kMaxWindowsPerDay) {
        return;
    }

    g_windows[day_index][g_window_count[day_index]] = window;
    g_window_count[day_index]++;
    normalize_day_windows(day_index);
}

void seed_default_schedule_data()
{
    for (uint8_t day = 0; day < kDaysPerWeek; ++day) {
        g_window_count[day] = 0;
    }

    for (uint8_t day = 0; day < 5; ++day) {
        add_window_for_day(day, {6, 0, 8, 30, LEVEL_BOOST, true});
        add_window_for_day(day, {8, 30, 16, 30, LEVEL_ECO, true});
    }

    add_window_for_day(5, {8, 0, 23, 0, LEVEL_NORMAL, true});
    add_window_for_day(6, {8, 0, 23, 0, LEVEL_NORMAL, true});
}

void style_timetable_static_ui()
{
    if (objects.timetable_tab != nullptr) {
        lv_obj_set_style_bg_color(objects.timetable_tab, lv_color_hex(0x0a1326), LV_PART_MAIN | LV_STATE_DEFAULT);
    }

    if (objects.obj79 != nullptr) {
        lv_obj_set_style_radius(objects.obj79, 22, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_bg_color(objects.obj79, lv_color_hex(0x131f36), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_color(objects.obj79, lv_color_hex(0x22324e), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_width(objects.obj79, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_pad_all(objects.obj79, 6, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_text_color(objects.obj79, lv_color_hex(0x8ea8cf), LV_PART_ITEMS | LV_STATE_DEFAULT);
        lv_obj_set_style_text_font(objects.obj79, &ui_font_robotomono_14, LV_PART_ITEMS | LV_STATE_DEFAULT);
        lv_obj_set_style_bg_color(objects.obj79, lv_color_hex(0x101c33), LV_PART_ITEMS | LV_STATE_DEFAULT);
        lv_obj_set_style_radius(objects.obj79, 14, LV_PART_ITEMS | LV_STATE_DEFAULT);
        lv_obj_set_style_bg_color(objects.obj79, lv_color_hex(0x14a8cf), LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_set_style_text_color(objects.obj79, lv_color_hex(0xffffff), LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_set_style_bg_color(objects.obj79, lv_color_hex(0x14a8cf), LV_PART_ITEMS | LV_STATE_PRESSED);
    }

    if (objects.lst_time_table != nullptr) {
        lv_obj_set_style_bg_opa(objects.lst_time_table, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_width(objects.lst_time_table, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_pad_left(objects.lst_time_table, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_pad_top(objects.lst_time_table, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_pad_bottom(objects.lst_time_table, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_pad_right(objects.lst_time_table, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_pad_row(objects.lst_time_table, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_pad_column(objects.lst_time_table, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_scrollbar_mode(objects.lst_time_table, LV_SCROLLBAR_MODE_OFF);
        lv_obj_set_style_width(objects.lst_time_table, 0, LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
        lv_obj_set_style_bg_opa(objects.lst_time_table, LV_OPA_TRANSP, LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
    }

    lv_obj_t *add_btn = resolve_button_obj(objects.btn_bypass_auto_2);
    if (add_btn != nullptr) {
        lv_obj_set_style_bg_color(add_btn, lv_color_hex(0x149fc5), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_color(add_btn, lv_color_hex(0x149fc5), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_width(add_btn, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_radius(add_btn, 16, LV_PART_MAIN | LV_STATE_DEFAULT);
    }

    lv_obj_t *copy_btn = resolve_button_obj(objects.btn_bypass_auto_3);
    if (copy_btn != nullptr) {
        lv_obj_set_style_bg_color(copy_btn, lv_color_hex(0x141f35), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_color(copy_btn, lv_color_hex(0x2a3b59), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_width(copy_btn, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_radius(copy_btn, 16, LV_PART_MAIN | LV_STATE_DEFAULT);
    }

    if (objects.obj80 != nullptr) {
        lv_obj_set_style_text_font(objects.obj80, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text_static(objects.obj80, kIconCopy);
    }
}

void refresh_timetable_list()
{
    if (objects.lst_time_table == nullptr) {
        return;
    }

    lv_obj_clean(objects.lst_time_table);
    lv_obj_set_layout(objects.lst_time_table, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(objects.lst_time_table, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(objects.lst_time_table, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);

    if (g_selected_day >= kDaysPerWeek) {
        g_selected_day = 0;
    }

    uint8_t count = g_window_count[g_selected_day];
    for (uint8_t i = 0; i < count; ++i) {
        const TimeWindow &w = g_windows[g_selected_day][i];
        uint16_t start_slot = time_to_slot(w.start_hour, w.start_minute);
        uint16_t end_slot = time_to_slot(w.end_hour, w.end_minute);

        lv_obj_t *card = lv_obj_create(objects.lst_time_table);
        lv_obj_set_width(card, LV_PCT(99));
        lv_obj_set_height(card, 56);
        lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_style_bg_color(card, lv_color_hex(0x111d33), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_color(card, lv_color_hex(0x243754), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_width(card, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_radius(card, 16, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_pad_all(card, 8, LV_PART_MAIN | LV_STATE_DEFAULT);

        lv_obj_t *start_dd = lv_dropdown_create(card);
        lv_obj_align(start_dd, LV_ALIGN_LEFT_MID, 6, 0);
        lv_dropdown_set_options_static(start_dd, g_time_options);
        lv_dropdown_set_selected(start_dd, start_slot);
        style_compact_dropdown(start_dd, 86);

        lv_obj_add_event_cb(
            start_dd,
            [](lv_event_t *e) {
                if (lv_event_get_code(e) != LV_EVENT_VALUE_CHANGED) {
                    return;
                }

                uint8_t index = static_cast<uint8_t>(reinterpret_cast<uintptr_t>(lv_event_get_user_data(e)));
                lv_obj_t *dd = lv_event_get_current_target(e);
                if (dd == nullptr || g_selected_day >= kDaysPerWeek || index >= g_window_count[g_selected_day]) {
                    return;
                }

                TimeWindow &window = g_windows[g_selected_day][index];
                uint16_t new_start = lv_dropdown_get_selected(dd);
                uint16_t end_slot_local = time_to_slot(window.end_hour, window.end_minute);
                update_window_from_slots(window, new_start, end_slot_local);
                normalize_day_windows(g_selected_day);
                mark_schedule_dirty();
                refresh_timetable_list();
            },
            LV_EVENT_VALUE_CHANGED,
            reinterpret_cast<void *>(static_cast<uintptr_t>(i)));

        lv_obj_t *end_dd = lv_dropdown_create(card);
        lv_obj_align(end_dd, LV_ALIGN_LEFT_MID, 98, 0);
        lv_dropdown_set_options_static(end_dd, g_time_options);
        lv_dropdown_set_selected(end_dd, end_slot);
        style_compact_dropdown(end_dd, 86);

        lv_obj_add_event_cb(
            end_dd,
            [](lv_event_t *e) {
                if (lv_event_get_code(e) != LV_EVENT_VALUE_CHANGED) {
                    return;
                }

                uint8_t index = static_cast<uint8_t>(reinterpret_cast<uintptr_t>(lv_event_get_user_data(e)));
                lv_obj_t *dd = lv_event_get_current_target(e);
                if (dd == nullptr || g_selected_day >= kDaysPerWeek || index >= g_window_count[g_selected_day]) {
                    return;
                }

                TimeWindow &window = g_windows[g_selected_day][index];
                uint16_t start_slot_local = time_to_slot(window.start_hour, window.start_minute);
                uint16_t new_end = lv_dropdown_get_selected(dd);
                update_window_from_slots(window, start_slot_local, new_end);
                normalize_day_windows(g_selected_day);
                mark_schedule_dirty();
                refresh_timetable_list();
            },
            LV_EVENT_VALUE_CHANGED,
            reinterpret_cast<void *>(static_cast<uintptr_t>(i)));

        lv_obj_t *mode_dd = lv_dropdown_create(card);
        lv_obj_align(mode_dd, LV_ALIGN_LEFT_MID, 190, 0);
        lv_dropdown_set_options_static(mode_dd, kLevelOptions);
        lv_dropdown_set_selected(mode_dd, (w.level <= LEVEL_AUTO) ? w.level : LEVEL_ECO);
        style_compact_dropdown(mode_dd, 154);

        lv_obj_add_event_cb(
            mode_dd,
            [](lv_event_t *e) {
                if (lv_event_get_code(e) != LV_EVENT_VALUE_CHANGED) {
                    return;
                }

                uint8_t index = static_cast<uint8_t>(reinterpret_cast<uintptr_t>(lv_event_get_user_data(e)));
                lv_obj_t *dd = lv_event_get_current_target(e);
                if (dd == nullptr || g_selected_day >= kDaysPerWeek || index >= g_window_count[g_selected_day]) {
                    return;
                }

                uint16_t selected = lv_dropdown_get_selected(dd);
                if (selected <= LEVEL_AUTO) {
                    g_windows[g_selected_day][index].level = static_cast<uint8_t>(selected);
                    normalize_day_windows(g_selected_day);
                    mark_schedule_dirty();
                    refresh_timetable_list();
                }
            },
            LV_EVENT_VALUE_CHANGED,
            reinterpret_cast<void *>(static_cast<uintptr_t>(i)));

        lv_obj_t *delete_btn = lv_btn_create(card);
        lv_obj_set_size(delete_btn, 56, 36);
        lv_obj_align(delete_btn, LV_ALIGN_RIGHT_MID, -8, 0);
        lv_obj_set_style_bg_color(delete_btn, lv_color_hex(0x4c0f2e), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_color(delete_btn, lv_color_hex(0xd72365), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_width(delete_btn, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_radius(delete_btn, 11, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_t *delete_lbl = lv_label_create(delete_btn);
        lv_obj_center(delete_lbl);
        lv_obj_set_style_text_color(delete_lbl, lv_color_hex(0xff6ea5), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_text_font(delete_lbl, &ui_font_icon_14, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text_static(delete_lbl, kIconTrash);

        lv_obj_add_event_cb(
            delete_btn,
            [](lv_event_t *e) {
                if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
                    return;
                }
                uint8_t index = static_cast<uint8_t>(reinterpret_cast<uintptr_t>(lv_event_get_user_data(e)));
                delete_window(g_selected_day, index);
                mark_schedule_dirty();
                refresh_timetable_list();
            },
            LV_EVENT_CLICKED,
            reinterpret_cast<void *>(static_cast<uintptr_t>(i)));
    }

    if (count == 0) {
        lv_obj_t *empty = lv_obj_create(objects.lst_time_table);
        lv_obj_set_width(empty, LV_PCT(100));
        lv_obj_set_height(empty, 72);
        lv_obj_clear_flag(empty, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_style_bg_color(empty, lv_color_hex(0x101b31), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_color(empty, lv_color_hex(0x243754), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_width(empty, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_radius(empty, 14, LV_PART_MAIN | LV_STATE_DEFAULT);

        lv_obj_t *empty_lbl = lv_label_create(empty);
        lv_obj_center(empty_lbl);
        lv_obj_set_style_text_font(empty_lbl, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_text_color(empty_lbl, lv_color_hex(0x9fb2cf), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_label_set_text_static(empty_lbl, "Keine Zeitfenster - mit + anlegen");
    }
}

void select_day(uint8_t day_index)
{
    if (day_index >= kDaysPerWeek) {
        return;
    }

    g_selected_day = day_index;

    if (objects.obj79 != nullptr) {
        lv_btnmatrix_set_btn_ctrl_all(objects.obj79, LV_BTNMATRIX_CTRL_CHECKABLE);
        lv_btnmatrix_set_one_checked(objects.obj79, true);
        lv_btnmatrix_set_btn_ctrl(objects.obj79, g_selected_day, LV_BTNMATRIX_CTRL_CHECKED);
    }

    refresh_timetable_list();
}

void register_timetable_callbacks()
{
    if (objects.obj79 != nullptr) {
        lv_obj_add_event_cb(
            objects.obj79,
            [](lv_event_t *e) {
                if (lv_event_get_code(e) != LV_EVENT_VALUE_CHANGED) {
                    return;
                }

                lv_obj_t *matrix = lv_event_get_current_target(e);
                if (matrix == nullptr) {
                    return;
                }

                uint16_t selected = lv_btnmatrix_get_selected_btn(matrix);
                if (selected < kDaysPerWeek) {
                    select_day(static_cast<uint8_t>(selected));
                }
            },
            LV_EVENT_VALUE_CHANGED,
            nullptr);
    }

    if (objects.btn_bypass_auto_2 != nullptr) {
        lv_obj_add_event_cb(
            objects.btn_bypass_auto_2,
            [](lv_event_t *e) {
                if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
                    return;
                }

                if (g_window_count[g_selected_day] >= kMaxWindowsPerDay) {
                    return;
                }

                uint16_t start_slot = 0;
                uint8_t existing_count = g_window_count[g_selected_day];
                for (uint8_t i = 0; i < existing_count; ++i) {
                    uint16_t candidate_end = window_end_slot(g_windows[g_selected_day][i]);
                    if (candidate_end > start_slot) {
                        start_slot = candidate_end;
                    }
                }

                if (start_slot >= (kTimeSlotCount - 1U)) {
                    return;
                }

                uint16_t end_slot = static_cast<uint16_t>(start_slot + 4U);
                if (end_slot > (kTimeSlotCount - 1U)) {
                    end_slot = static_cast<uint16_t>(kTimeSlotCount - 1U);
                }

                uint8_t start_hour = 0;
                uint8_t start_minute = 0;
                uint8_t end_hour = 0;
                uint8_t end_minute = 0;
                slot_to_time(start_slot, start_hour, start_minute);
                slot_to_time(end_slot, end_hour, end_minute);
                uint8_t level = static_cast<uint8_t>(existing_count % 7U);

                add_window_for_day(g_selected_day, {start_hour, start_minute, end_hour, end_minute, level, true});
                normalize_day_windows(g_selected_day);
                mark_schedule_dirty();
                refresh_timetable_list();
            },
            LV_EVENT_CLICKED,
            nullptr);
    }

    if (objects.btn_bypass_auto_3 != nullptr) {
        lv_obj_add_event_cb(
            objects.btn_bypass_auto_3,
            [](lv_event_t *e) {
                if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
                    return;
                }

                for (uint8_t day = 0; day < kDaysPerWeek; ++day) {
                    if (day == g_selected_day) {
                        continue;
                    }

                    g_window_count[day] = g_window_count[g_selected_day];
                    for (uint8_t i = 0; i < g_window_count[g_selected_day]; ++i) {
                        g_windows[day][i] = g_windows[g_selected_day][i];
                    }
                    normalize_day_windows(day);
                }

                mark_schedule_dirty();
                refresh_timetable_list();
            },
            LV_EVENT_CLICKED,
            nullptr);
    }
}

} // namespace

extern "C" void action_action_timetable_clicked(lv_event_t *e)
{
    (void)e;

    if (objects.page_panel != nullptr) {
        uint16_t current = lv_tabview_get_tab_act(objects.page_panel);
        if (current != 4) {
            lv_tabview_set_act(objects.page_panel, 4, LV_ANIM_OFF);
        }
    }

    update_menu_buttons_for_schedule();
    refresh_timetable_list();
}

void timetable_page_init()
{
    build_time_options();
    if (!load_schedule_from_flash()) {
        seed_default_schedule_data();
        save_schedule_to_flash();
    }
    style_timetable_static_ui();
    register_timetable_callbacks();
    select_day(g_selected_day);

    if (objects.page_panel != nullptr) {
        g_timetable_tab_was_active = (lv_tabview_get_tab_act(objects.page_panel) == 4);
    } else {
        g_timetable_tab_was_active = false;
    }
}

void timetable_page_tick(uint32_t now_ms)
{
    (void)now_ms;
    bool timetable_tab_active = false;
    if (objects.page_panel != nullptr) {
        timetable_tab_active = (lv_tabview_get_tab_act(objects.page_panel) == 4);
    }

    // Kein zyklisches Speichern: nur einmalig beim Verlassen der Zeitplan-Seite schreiben.
    if (g_schedule_dirty && g_timetable_tab_was_active && !timetable_tab_active) {
        save_schedule_to_flash();
        g_schedule_dirty = false;
    }

    g_timetable_tab_was_active = timetable_tab_active;
}

void timetable_page_flush_pending_save()
{
    if (!g_schedule_dirty) {
        return;
    }

    save_schedule_to_flash();
    g_schedule_dirty = false;
}

bool timetable_page_get_active_level(uint8_t &level)
{
    uint32_t window_id = 0;
    return timetable_page_get_active_window(level, window_id);
}

bool timetable_page_get_active_window(uint8_t &level, uint32_t &window_id)
{
    time_t now = time(nullptr);
    struct tm timeinfo;
    if (now <= 0 || localtime_r(&now, &timeinfo) == nullptr) {
        return false;
    }

    uint8_t day = static_cast<uint8_t>((timeinfo.tm_wday + 6) % 7);
    if (day >= kDaysPerWeek) {
        return false;
    }

    uint16_t now_slot = time_to_slot(static_cast<uint8_t>(timeinfo.tm_hour), static_cast<uint8_t>(timeinfo.tm_min));
    uint8_t count = g_window_count[day];

    for (uint8_t i = 0; i < count; ++i) {
        const TimeWindow &w = g_windows[day][i];
        if (!w.active) {
            continue;
        }

        uint16_t start_slot = window_start_slot(w);
        uint16_t end_slot = window_end_slot(w);
        if (now_slot >= start_slot && now_slot < end_slot) {
            level = w.level;
            // Encodes day, index and slot range to detect transitions reliably.
            window_id = (static_cast<uint32_t>(day) << 24)
                        | (static_cast<uint32_t>(i) << 16)
                        | (static_cast<uint32_t>(start_slot) << 8)
                        | static_cast<uint32_t>(end_slot);
            return true;
        }
    }

    return false;
}