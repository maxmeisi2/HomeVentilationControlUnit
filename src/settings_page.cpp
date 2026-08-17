#include "settings_page.h"

#include <Preferences.h>
#include <WiFi.h>

#include "gui_communication.h"
#include "log_page.h"
#include "ui/screens.h"

namespace {

String g_selected_ssid;
String g_pending_password;
bool g_connect_in_progress = false;
uint32_t g_connect_started_ms = 0;
uint32_t g_last_status_refresh_ms = 0;
bool g_scan_in_progress = false;
bool g_scan_retry_once = false;
bool g_startup_scan_after_connect_pending = false;

constexpr uint8_t kMaxNetworks = 32;
lv_obj_t *g_network_buttons[kMaxNetworks] = {nullptr};
String g_network_ssids[kMaxNetworks];
uint8_t g_network_count = 0;

constexpr uint32_t kConnectTimeoutMs = 15000;
constexpr uint32_t kStatusRefreshIntervalMs = 1000;
constexpr const char *kPrefsNamespace = "hvac_state";
constexpr const char *kPrefsWifiSsidKey = "wifi_ssid";
constexpr const char *kPrefsWifiPassKey = "wifi_pass";

void save_wlan_credentials(const String &ssid, const String &password)
{
    if (ssid.isEmpty()) {
        return;
    }

    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, false)) {
        return;
    }

    prefs.putString(kPrefsWifiSsidKey, ssid);
    prefs.putString(kPrefsWifiPassKey, password);
    prefs.end();
}

bool load_saved_wlan_credentials(String &ssid_out, String &password_out)
{
    Preferences prefs;
    if (!prefs.begin(kPrefsNamespace, true)) {
        return false;
    }

    ssid_out = prefs.getString(kPrefsWifiSsidKey, "");
    password_out = prefs.getString(kPrefsWifiPassKey, "");
    prefs.end();

    return !ssid_out.isEmpty();
}

void open_password_prompt_for_network(const String &ssid);

void set_connection_info(const String &info)
{
    set_var_txt_connected_info(info.c_str());
}

void set_indicator_enabled(lv_obj_t *indicator, bool enabled)
{
    if (indicator == nullptr) {
        return;
    }

    if (enabled) {
        lv_obj_clear_state(indicator, LV_STATE_DISABLED);
    } else {
        lv_obj_add_state(indicator, LV_STATE_DISABLED);
    }
}

void set_all_indicators_disabled_on_startup()
{
    set_indicator_enabled(objects.indicator_system_error, false);
    set_indicator_enabled(objects.indicator_freeze, false);
    set_indicator_enabled(objects.indicator_connection, false);
    set_indicator_enabled(objects.indicator_filter, false);
    set_indicator_enabled(objects.indicator_communication_error, false);
}

void configure_password_input_keyboard()
{
    if (objects.ta_wlan_password != nullptr) {
        lv_textarea_set_one_line(objects.ta_wlan_password, true);
    }

    if (objects.obj87 == nullptr) {
        return;
    }

    if (objects.ta_wlan_password != nullptr) {
        lv_keyboard_set_textarea(objects.obj87, objects.ta_wlan_password);
    }
}

void on_wlan_network_btn_event(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_CLICKED && code != LV_EVENT_SHORT_CLICKED && code != LV_EVENT_PRESSED) {
        return;
    }

    lv_obj_t *btn = lv_event_get_current_target(e);
    if (btn == nullptr) {
        return;
    }

    for (uint8_t i = 0; i < g_network_count; ++i) {
        if (g_network_buttons[i] == btn) {
            open_password_prompt_for_network(g_network_ssids[i]);
            return;
        }
    }
}

void open_password_prompt_for_network(const String &ssid)
{
    g_selected_ssid = ssid;
    set_var_txt_wlan_password("");
    set_var_hide_password_input(false);

    if (objects.pn_wlan_password_input != nullptr) {
        lv_obj_clear_flag(objects.pn_wlan_password_input, LV_OBJ_FLAG_HIDDEN);
        // Panel wird vor dem verschachtelten Settings-Tabview erzeugt und liegt daher im
        // Z-Order dahinter; ohne move_foreground bleibt es vom Tabview-Inhalt verdeckt.
        lv_obj_move_foreground(objects.pn_wlan_password_input);
    }
    if (objects.ta_wlan_password != nullptr) {
        lv_obj_clear_state(objects.ta_wlan_password, LV_STATE_FOCUSED);
        lv_obj_add_state(objects.ta_wlan_password, LV_STATE_FOCUSED);
    }

    set_connection_info("Passwort eingeben und Enter druecken");
}

void refresh_current_connection_view()
{
    wl_status_t status = WiFi.status();
    if (status == WL_CONNECTED) {
        String ssid = WiFi.SSID();
        String info = "Verbunden: ";
        info += WiFi.localIP().toString();
        set_var_txt_connected_ssid(ssid.c_str());
        set_connection_info(info);
        set_indicator_enabled(objects.indicator_connection, true);
        return;
    }

    set_var_txt_connected_ssid("");
    set_connection_info("nicht verbunden");
    set_indicator_enabled(objects.indicator_connection, false);
}

void clear_network_list_state()
{
    if (objects.lst_found_wlan_networks == nullptr) {
        return;
    }

    lv_obj_clean(objects.lst_found_wlan_networks);
    g_network_count = 0;
    for (uint8_t i = 0; i < kMaxNetworks; ++i) {
        g_network_buttons[i] = nullptr;
        g_network_ssids[i] = "";
    }
}

void scan_and_fill_network_list_from_results(int16_t count)
{
    if (objects.lst_found_wlan_networks == nullptr) {
        return;
    }

    clear_network_list_state();

    if (count <= 0) {
        lv_obj_t *btn = lv_list_add_btn(objects.lst_found_wlan_networks, LV_SYMBOL_WARNING, "Keine WLAN-Netze gefunden");
        if (btn != nullptr) {
            lv_obj_add_state(btn, LV_STATE_DISABLED);
        }
        return;
    }

    for (int16_t i = 0; i < count && g_network_count < kMaxNetworks; ++i) {
        String ssid = WiFi.SSID(i);
        String item = ssid;
        item += " (";
        item += String(WiFi.RSSI(i));
        item += " dBm)";

        lv_obj_t *btn = lv_list_add_btn(objects.lst_found_wlan_networks, LV_SYMBOL_WIFI, item.c_str());
        if (btn != nullptr) {
            g_network_buttons[g_network_count] = btn;
            g_network_ssids[g_network_count] = ssid;
            g_network_count++;
            lv_obj_add_event_cb(btn, on_wlan_network_btn_event, LV_EVENT_ALL, nullptr);
        }
    }

    WiFi.scanDelete();
}

void request_wlan_scan()
{
    // Do not interrupt an active connect attempt; this would cancel auto-reconnect.
    if (g_connect_in_progress) {
        set_connection_info("Verbinde... Scan spaeter");
        return;
    }

    // Reset failed states before scanning.
    if (WiFi.status() == WL_CONNECT_FAILED || WiFi.status() == WL_NO_SSID_AVAIL) {
        WiFi.disconnect(false, false);
    }

    WiFi.mode(WIFI_STA);

    clear_network_list_state();
    set_connection_info("scanne...");
    g_scan_retry_once = false;

    WiFi.scanDelete();
    int16_t ret = WiFi.scanNetworks(true, true);
    if (ret == WIFI_SCAN_RUNNING) {
        g_scan_in_progress = true;
        return;
    }

    if (ret >= 0) {
        g_scan_in_progress = false;
        scan_and_fill_network_list_from_results(ret);
        refresh_current_connection_view();
        return;
    }

    g_scan_in_progress = false;
    set_connection_info("Scan fehlgeschlagen");
}

void process_wlan_scan()
{
    if (!g_scan_in_progress) {
        return;
    }

    int16_t res = WiFi.scanComplete();
    if (res == WIFI_SCAN_RUNNING) {
        return;
    }

    g_scan_in_progress = false;
    if (res >= 0) {
        scan_and_fill_network_list_from_results(res);
        refresh_current_connection_view();
        return;
    }

    if (!g_scan_retry_once) {
        g_scan_retry_once = true;
        set_connection_info("scanne...");
        WiFi.scanDelete();
        int16_t retry = WiFi.scanNetworks(true, true);
        if (retry == WIFI_SCAN_RUNNING) {
            g_scan_in_progress = true;
            return;
        }
        if (retry >= 0) {
            scan_and_fill_network_list_from_results(retry);
            refresh_current_connection_view();
            return;
        }
    }

    set_connection_info("Scan fehlgeschlagen");
}

void begin_connect_with_selected_ssid()
{
    if (g_selected_ssid.isEmpty()) {
        set_connection_info("Bitte zuerst WLAN in der Liste waehlen");
        return;
    }

    String password = get_var_txt_wlan_password();
    g_pending_password = password;
    set_var_hide_password_input(true);

    WiFi.mode(WIFI_STA);
    WiFi.begin(g_selected_ssid.c_str(), password.c_str());

    g_connect_in_progress = true;
    g_connect_started_ms = millis();

    set_var_txt_connected_ssid(g_selected_ssid.c_str());
    set_connection_info("Verbinde...");
    set_indicator_enabled(objects.indicator_connection, false);
}

void try_auto_connect_from_saved_credentials()
{
    String saved_ssid;
    String saved_password;
    if (!load_saved_wlan_credentials(saved_ssid, saved_password)) {
        return;
    }

    g_selected_ssid = saved_ssid;
    g_pending_password = saved_password;

    WiFi.mode(WIFI_STA);
    WiFi.begin(saved_ssid.c_str(), saved_password.c_str());

    g_connect_in_progress = true;
    g_connect_started_ms = millis();

    set_var_txt_connected_ssid(saved_ssid.c_str());
    set_connection_info("Verbinde mit gespeichertem WLAN...");
}

void register_settings_callbacks()
{
    if (objects.btn_refresh_current_connection != nullptr) {
        lv_obj_add_event_cb(
            objects.btn_refresh_current_connection,
            [](lv_event_t *e) {
                (void)e;
                refresh_current_connection_view();
                request_wlan_scan();
            },
            LV_EVENT_CLICKED,
            nullptr);
    }

    if (objects.obj87 != nullptr) {
        lv_obj_add_event_cb(
            objects.obj87,
            [](lv_event_t *e) {
                lv_event_code_t code = lv_event_get_code(e);
                if (code == LV_EVENT_READY) {
                    begin_connect_with_selected_ssid();
                } else if (code == LV_EVENT_CANCEL) {
                    set_var_hide_password_input(true);
                    set_connection_info("Eingabe abgebrochen");
                } else if (code == LV_EVENT_VALUE_CHANGED) {
                    lv_obj_t *kb = lv_event_get_current_target(e);
                    if (kb == nullptr) {
                        return;
                    }

                    uint16_t selected_btn = lv_btnmatrix_get_selected_btn(kb);
                    const char *btn_text = lv_btnmatrix_get_btn_text(kb, selected_btn);
                    if (btn_text == nullptr) {
                        return;
                    }

                    if (strcmp(btn_text, LV_SYMBOL_OK) == 0 || strcmp(btn_text, LV_SYMBOL_NEW_LINE) == 0 || strcmp(btn_text, "Enter") == 0) {
                        begin_connect_with_selected_ssid();
                    }
                }
            },
            LV_EVENT_ALL,
            nullptr);
    }

    if (objects.btn_cancel_password_input != nullptr) {
        lv_obj_t *cancel_btn = lv_obj_get_parent(objects.btn_cancel_password_input);
        if (cancel_btn != nullptr) {
            lv_obj_add_event_cb(
                cancel_btn,
                [](lv_event_t *e) {
                    (void)e;
                    set_var_hide_password_input(true);
                    set_connection_info("Eingabe abgebrochen");
                },
                LV_EVENT_CLICKED,
                nullptr);
        }
    }
}

} // namespace

void settings_page_init()
{
    set_all_indicators_disabled_on_startup();
    configure_password_input_keyboard();
    set_var_hide_password_input(true);
    set_var_txt_wlan_password("");
    refresh_current_connection_view();

    register_settings_callbacks();
    try_auto_connect_from_saved_credentials();

    if (!g_connect_in_progress) {
        request_wlan_scan();
        g_startup_scan_after_connect_pending = false;
    } else {
        g_startup_scan_after_connect_pending = true;
    }
}

void settings_page_tick(uint32_t now_ms)
{
    process_wlan_scan();

    static bool s_was_connected = false;
    bool is_connected_now = (WiFi.status() == WL_CONNECTED);
    if (s_was_connected && !is_connected_now && !g_connect_in_progress) {
        log_page_add("WLAN-Verbindung getrennt.");
    }
    s_was_connected = is_connected_now;

    if ((now_ms - g_last_status_refresh_ms) >= kStatusRefreshIntervalMs && !g_scan_in_progress && !g_connect_in_progress) {
        g_last_status_refresh_ms = now_ms;
        refresh_current_connection_view();
    }

    if (g_connect_in_progress) {
        if (WiFi.status() == WL_CONNECTED) {
            g_connect_in_progress = false;
            save_wlan_credentials(WiFi.SSID(), g_pending_password);
            refresh_current_connection_view();
            log_page_add("WLAN verbunden: " + WiFi.SSID() + " (" + WiFi.localIP().toString() + ")");

            if (g_startup_scan_after_connect_pending) {
                g_startup_scan_after_connect_pending = false;
                request_wlan_scan();
            }
            return;
        }

        if ((now_ms - g_connect_started_ms) > kConnectTimeoutMs) {
            g_connect_in_progress = false;
            set_connection_info("Verbindung fehlgeschlagen (Timeout)");
            log_page_add("WLAN-Verbindung fehlgeschlagen (Timeout): " + g_selected_ssid);
        }
    }
}
