#include "log_page.h"

#include <time.h>

#include "ui/ui.h"

namespace {

constexpr uint8_t kMaxLogEntries = 100;

String g_entries[kMaxLogEntries];
uint8_t g_count = 0;
uint8_t g_head = 0; // Index des aeltesten Eintrags im Ringpuffer

String format_timestamp()
{
    time_t now = time(nullptr);
    struct tm timeinfo;
    if (now <= 0 || localtime_r(&now, &timeinfo) == nullptr) {
        return String("--:--:--");
    }
    char buf[9];
    strftime(buf, sizeof(buf), "%H:%M:%S", &timeinfo);
    return String(buf);
}

void refresh_display()
{
    if (objects.txt_log_view == nullptr) {
        return;
    }

    size_t total_length = 0;
    for (uint8_t i = 0; i < g_count; ++i) {
        uint8_t idx = static_cast<uint8_t>((g_head + i) % kMaxLogEntries);
        total_length += g_entries[idx].length() + 1; // +1 fuer Zeilentrenner
    }

    String combined;
    combined.reserve(total_length); // eine Allokation statt wiederholtem Nachwachsen (weniger Heap-Fragmentierung)
    for (uint8_t i = 0; i < g_count; ++i) {
        uint8_t idx = static_cast<uint8_t>((g_head + i) % kMaxLogEntries);
        combined += g_entries[idx];
        if (i + 1 < g_count) {
            combined += "\n";
        }
    }

    lv_textarea_set_text(objects.txt_log_view, combined.c_str());
    lv_textarea_set_cursor_pos(objects.txt_log_view, LV_TEXTAREA_CURSOR_LAST);
}

} // namespace

void log_page_init()
{
    if (objects.txt_log_view != nullptr) {
        // screens.c setzt max_length=128; lv_textarea_set_text() haelt sich daran (kappt still
        // nach 128 Zeichen) - fuer die Log-Anzeige aufheben, sonst werden nur die ersten Eintraege angezeigt.
        lv_textarea_set_max_length(objects.txt_log_view, 0);

        // Kein Zeilenumbruch: das interne Label wird so breit wie der laengste Eintrag, dafuer ist
        // das Feld in beide Richtungen per Touch scrollbar statt den Text im Kasten umzubrechen.
        // Dafuer muss CLICKABLE gesetzt bleiben (LVGL braucht das fuer Scroll-per-Touch); es ist
        // kein Keyboard angebunden, daher poppt trotzdem keine Tastatur auf.
        lv_obj_t *label = lv_textarea_get_label(objects.txt_log_view);
        if (label != nullptr) {
            lv_obj_set_width(label, LV_SIZE_CONTENT);
        }
        lv_obj_set_scroll_dir(objects.txt_log_view, LV_DIR_ALL);
    }
    refresh_display();
}

void log_page_add(const String &message)
{
    String entry = "[" + format_timestamp() + "] " + message;

    uint8_t write_index;
    if (g_count < kMaxLogEntries) {
        write_index = static_cast<uint8_t>((g_head + g_count) % kMaxLogEntries);
        g_count++;
    } else {
        write_index = g_head;
        g_head = static_cast<uint8_t>((g_head + 1) % kMaxLogEntries);
    }
    g_entries[write_index] = entry;

    refresh_display();
}
