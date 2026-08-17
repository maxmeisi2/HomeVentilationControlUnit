#include "modbus_settings_page.h"

#include <Preferences.h>
#include <stdlib.h>

#include "log_page.h"
#include "modbus_server_module.h"
#include "ui/ui.h"

namespace {

constexpr const char *kPrefsNamespace = "hvac_state";
constexpr const char *kPrefsEnabledKey = "mb_enabled";
constexpr const char *kPrefsPortKey = "mb_port";
constexpr uint16_t kDefaultPort = 502;

bool g_enabled = true;
uint16_t g_port = kDefaultPort;

void load_settings()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, true)) {
        return;
    }
    g_enabled = prefs.getBool(kPrefsEnabledKey, true);
    g_port = prefs.getUShort(kPrefsPortKey, kDefaultPort);
    prefs.end();

    if (g_port == 0) {
        g_port = kDefaultPort;
    }
}

void save_settings()
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, false)) {
        return;
    }
    prefs.putBool(kPrefsEnabledKey, g_enabled);
    prefs.putUShort(kPrefsPortKey, g_port);
    prefs.end();
}

void on_enable_changed(lv_event_t *e)
{
    (void)e;
    if (objects.sw_modbus_enable == nullptr) {
        return;
    }
    g_enabled = lv_obj_has_state(objects.sw_modbus_enable, LV_STATE_CHECKED);
    save_settings();
    modbus_server_module_apply_settings(g_port, g_enabled);
    log_page_add(g_enabled ? "MODBUS-Server aktiviert." : "MODBUS-Server deaktiviert.");
}

void on_port_changed(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_READY && code != LV_EVENT_DEFOCUSED) {
        return;
    }
    if (objects.txt_modbus_port == nullptr) {
        return;
    }

    const char *text = lv_textarea_get_text(objects.txt_modbus_port);
    long parsed = (text != nullptr) ? strtol(text, nullptr, 10) : 0;
    if (parsed <= 0 || parsed > 65535 || static_cast<uint16_t>(parsed) == g_port) {
        return;
    }

    g_port = static_cast<uint16_t>(parsed);
    save_settings();
    modbus_server_module_apply_settings(g_port, g_enabled);
    log_page_add("MODBUS-Port geaendert auf " + String(g_port) + ".");
}

} // namespace

void modbus_settings_page_init()
{
    load_settings();
    modbus_server_module_apply_settings(g_port, g_enabled);

    if (objects.sw_modbus_enable != nullptr) {
        if (g_enabled) {
            lv_obj_add_state(objects.sw_modbus_enable, LV_STATE_CHECKED);
        } else {
            lv_obj_clear_state(objects.sw_modbus_enable, LV_STATE_CHECKED);
        }
        lv_obj_add_event_cb(objects.sw_modbus_enable, on_enable_changed, LV_EVENT_VALUE_CHANGED, nullptr);
    }

    if (objects.txt_modbus_port != nullptr) {
        char buf[8];
        snprintf(buf, sizeof(buf), "%u", g_port);
        lv_textarea_set_text(objects.txt_modbus_port, buf);
        lv_obj_add_event_cb(objects.txt_modbus_port, on_port_changed, LV_EVENT_ALL, nullptr);
    }

    if (objects.kb_modbus_port != nullptr && objects.txt_modbus_port != nullptr) {
        lv_keyboard_set_textarea(objects.kb_modbus_port, objects.txt_modbus_port);
    }
}
