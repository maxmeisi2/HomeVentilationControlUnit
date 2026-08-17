/**
 * @file main.cpp
 * @brief Vollständig korrigierte Initialisierung für Waveshare ESP32-S3-Touch-LCD-4B
 * @details Behebt das Problem der nicht funktionierenden Hintergrundbeleuchtung und Display-Initialisierung.
 */

#include "main_include.h"
#include <time.h>
#include "auto_ventilation_module.h"
#include "bypass_filter_module.h"
#include "clock_settings_page.h"
#include "display_settings_page.h"
#include "energy_page.h"
#include "gui_communication.h"
#include "intercom_module.h"
#include "intercom_sensor_module.h"
#include "log_page.h"
#include "modbus_server_module.h"
#include "modbus_settings_page.h"
#include "ota_module.h"
#include "sensor_settings_page.h"
#include "settings_page.h"
#include "summer_switchoff_module.h"
#include "temperature_page.h"
#include "timetable_page.h"
#include "ventilation_frost_control_module.h"
#include "wifi_time_manager.h"



// ---------------------------------------------------------------------------
// UI initialization is handled by the dedicated UI module
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Hauptprogramm mit korrigierter Initialisierungsreihenfolge
// ---------------------------------------------------------------------------

#define VENT_INTAKE 0
#define VENT_EXHAUST 1
#define VENT_COUNT 2
static int g_vent_percent[VENT_COUNT] = {0, 0};
static IntercomModule g_intercom;

static TaskHandle_t g_core1_control_task_handle = nullptr;

constexpr uint32_t kUiAutoReturnInactivityMs = 120000;

static GuiDisplayState g_gui_state;
static int g_last_manual_level = -1;
static int g_last_manual_percent = -1;
static bool g_manual_override_latched = false;
static uint32_t g_last_active_timetable_window_id = 0;
static bool g_had_active_timetable_window = false;

static String get_rtc_time_string();
static void loop_core1(void *parameter);

static int level_to_percent(int level)
{
    switch (level) {
        case 0:
            return 0;
        case 1:
            return 15;
        case 2:
            return 25;
        case 3:
            return 50;
        case 4:
            return 85;
        case 5:
            return 100;
        case 100:
        default:
            return 50;
    }
}

static int timetable_level_to_control_level(uint8_t timetable_level)
{
    switch (timetable_level) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        case 4:
            return 4;
        case 5:
            return 5;
        case 6:
            return 100;
        default:
            return 100;
    }
}

static bool bypass_cmd_stop()
{
    return g_intercom.set_bypass_stop();
}

static bool bypass_cmd_close()
{
    return g_intercom.set_bypass_close();
}

static bool bypass_cmd_open()
{
    return g_intercom.set_bypass_open();
}

String get_rtc_time_string()
{
    struct tm timeinfo;
    time_t now = time(nullptr);

    if (now <= 0 || localtime_r(&now, &timeinfo) == nullptr) {
        return String("00:00");
    }

    char buffer[6];
    strftime(buffer, sizeof(buffer), "%H:%M", &timeinfo);
    return String(buffer);
}

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("\n--- Waveshare ESP32-S3-Touch-LCD-4B Startup ---");

    setup_display();
    log_page_init();
    log_page_add("System gestartet.");
    energy_page_init();
    temperature_page_init();
    bypass_filter_module_init();
    g_intercom.begin(Serial0, 115200, 600); // physische TXD0/RXD0-Pins (UART0), da Serial per USB-CDC belegt ist
    intercom_sensor_module_init();
    ventilation_frost_control_module_init();
    bypass_filter_module_set_command_handlers(bypass_cmd_stop, bypass_cmd_close, bypass_cmd_open);
    wifi_time_manager_init();
    gui_update_display_state_runtime(
        g_gui_state,
        millis(),
        g_vent_percent[VENT_INTAKE],
        g_vent_percent[VENT_EXHAUST],
        bypass_filter_module_get_state().bypass_moving);
    gui_push_display_state(g_gui_state, bypass_filter_module_get_state());
    init_ventilation_level_default_state();
    settings_page_init(); // startet WiFi.mode()/WiFi.begin() -> lwIP-Stack wird hier erst initialisiert
    ota_module_init();
    clock_settings_page_init();
    display_settings_page_init();
    sensor_settings_page_init();
    summer_switchoff_module_init();
    modbus_server_module_init(); // muss NACH settings_page_init() laufen, sonst crasht WiFiServer::begin() (lwIP-Mbox noch nicht bereit)
    modbus_settings_page_init(); // laedt Port/Enabled und startet den Server bei Bedarf
    timetable_page_init();
    action_action_ventilation_clicked(nullptr);

    xTaskCreatePinnedToCore(
        loop_core1,
        "core1_control",
        8192,
        nullptr,
        2,
        &g_core1_control_task_handle,
        1);

    if (g_core1_control_task_handle == nullptr) {
        Serial.println("Fehler: Core1-Control-Task konnte nicht erstellt werden.");
    }

    Serial.println("System erfolgreich gestartet und UI geladen!");
}


void loop() {
    // Core 0 war bisher ungenutzt (nur Idle-Delay) - uebernimmt jetzt das Modbus-Netzwerk-I/O
    // (reines TCP-Handling, keine LVGL-/I2C-Zugriffe), um Core 1 (GUI/Sensorik/Regelung) zu entlasten.
    // 1ms statt 10ms: bedient den TCP-Socket ~1000x/s, damit schnell aufeinanderfolgende Requests
    // (Bursts) nicht am Poll-Intervall haengen bleiben und Client-Timeouts verursachen.
    uint32_t now = millis();
    modbus_server_module_network_tick(now);
    vTaskDelay(pdMS_TO_TICKS(1));
}



static void loop_core1(void *parameter)
{
    (void)parameter;

    uint32_t last_lvgl = 0;
    uint32_t last_time_update = 0;
    uint32_t last_guival_update = 0;

    Serial.printf("Core1-Control-Task gestartet auf Core %d\n", xPortGetCoreID());

    while (true) {
        uint32_t now = millis();

        settings_page_tick(now);
        timetable_page_tick(now);
        wifi_time_manager_tick(now);
        clock_settings_page_tick(now);
        g_intercom.tick(now);
        intercom_sensor_module_tick(g_intercom, now);
        ota_module_tick(now);
        gui_set_error_indicator_active(intercom_sensor_module_is_error_active(now), intercom_sensor_module_get_last_error());
        bypass_filter_module_tick(now);
        modbus_server_module_tick(now, g_vent_percent[VENT_INTAKE], g_vent_percent[VENT_EXHAUST]);
        gui_handle_inactivity_auto_return(kUiAutoReturnInactivityMs);
        update_backlight_dimming();
  
        if ((now - last_lvgl) >= 50) {
            last_lvgl = now;
            int requested_supply_percent = 0;
            int requested_exhaust_percent = 0;
            (void)requested_exhaust_percent;
            gui_get_requested_ventilation_percents(requested_supply_percent, requested_exhaust_percent);
            int selected_level = gui_get_selected_ventilation_level();

            if (selected_level != g_last_manual_level || requested_supply_percent != g_last_manual_percent) {
                g_manual_override_latched = true;
                g_last_manual_level = selected_level;
                g_last_manual_percent = requested_supply_percent;
            }

            uint8_t timetable_level = 0;
            uint32_t timetable_window_id = 0;
            bool has_active_window = timetable_page_get_active_window(timetable_level, timetable_window_id);

            if (has_active_window) {
                bool window_changed = (!g_had_active_timetable_window) || (timetable_window_id != g_last_active_timetable_window_id);
                if (window_changed) {
                    g_manual_override_latched = false;
                }
                g_last_active_timetable_window_id = timetable_window_id;
            }
            g_had_active_timetable_window = has_active_window;

            if (has_active_window && !g_manual_override_latched) {
                int control_level = timetable_level_to_control_level(timetable_level);
                // Zeitplan-Stufe auch in Anzeige/Auswahl abbilden, nicht nur intern regeln.
                if (gui_get_selected_ventilation_level() != control_level) {
                    gui_set_ventilation_level_external(control_level);
                }
                selected_level = control_level;
                requested_supply_percent = level_to_percent(control_level);
                // Referenz nachziehen, damit dieser programmgesteuerte Wechsel nicht als
                // manuelle Aenderung (Override) erkannt wird.
                g_last_manual_level = control_level;
                g_last_manual_percent = requested_supply_percent;
            }

            if (selected_level == 100) {
                requested_supply_percent = auto_ventilation_module_compute_percent(temperature_page_get_values());
            }

            // Temperaturpause (Sommer-Abschaltung): externe Aussenluft > Sollwert -> alle Luefter aus.
            if (summer_switchoff_is_pause_active()) {
                selected_level = 0;
                requested_supply_percent = 0;
            }

            ventilation_frost_control_module_tick(
                g_intercom,
                now,
                g_gui_state.txt_temperature_outside_air,
                g_gui_state.txt_temperature_exhaust_air,
                g_gui_state.txt_temperature_supply_air,
                requested_supply_percent,
                selected_level,
                g_vent_percent[VENT_INTAKE],
                g_vent_percent[VENT_EXHAUST]);

            gui_update_display_state_runtime(
                g_gui_state,
                now,
                g_vent_percent[VENT_INTAKE],
                g_vent_percent[VENT_EXHAUST],
                bypass_filter_module_get_state().bypass_moving);

            gui_tick_runtime(g_vent_percent[VENT_INTAKE], g_vent_percent[VENT_EXHAUST]);
        }

        if ((now - last_time_update) >= 500) {
            last_time_update = now;
            g_gui_state.txt_time = get_rtc_time_string();
        }

        if ((now - last_guival_update) >= 250) {
            last_guival_update = now;
            gui_push_display_state(g_gui_state, bypass_filter_module_get_state());
        }

        vTaskDelay(pdMS_TO_TICKS(1));
    }
}
