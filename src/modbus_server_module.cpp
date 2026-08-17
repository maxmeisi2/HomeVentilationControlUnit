#include "modbus_server_module.h"

#include <math.h>
#include <new>

#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <ModbusIP_ESP8266.h>

#include "bypass_filter_module.h"
#include "energy_page.h"
#include "gui_communication.h"
#include "log_page.h"
#include "sensor_settings_page.h"
#include "temperature_page.h"

namespace {

constexpr uint16_t kHoldingAddrVentilationLevel = 0;
constexpr uint16_t kHoldingAddrBypassMode = 1;
constexpr uint16_t kHoldingAddrExtHumidity = 2;
constexpr uint16_t kHoldingAddrExtCo2 = 3;
constexpr uint16_t kHoldingAddrExtTempOutside = 4;

constexpr uint16_t kInputAddrIntakePercent = 0;
constexpr uint16_t kInputAddrExhaustPercent = 1;
constexpr uint16_t kInputAddrBypassStatus = 2;
constexpr uint16_t kInputAddrTempSupply = 3;
constexpr uint16_t kInputAddrTempExtract = 4;
constexpr uint16_t kInputAddrTempExhaust = 5;
constexpr uint16_t kInputAddrTempOutside = 6;
constexpr uint16_t kInputAddrFilterDays = 7;
constexpr uint16_t kInputAddrFilterPercent = 8;
constexpr uint16_t kInputAddrPowerW = 9;
constexpr uint16_t kInputAddrMonthKwh = 10;

const int kValidVentilationLevels[] = {0, 1, 2, 3, 4, 5, 100};

constexpr uint16_t kInvalidTempRegister = 0x8000; // -32768: kein gueltiger Messwert / Sensorfehler

// Ungueltige Sensorwerte werden als "--.-"/"---" hinterlegt (kein Ziffernzeichen); solche Strings
// duerfen nicht als 0.0 gemeldet werden, sonst kann ein Client Sensorfehler nicht von echten 0 C unterscheiden.
bool temp_string_has_digit(const String &value)
{
    for (size_t i = 0; i < value.length(); ++i) {
        if (value[i] >= '0' && value[i] <= '9') {
            return true;
        }
    }
    return false;
}

ModbusIP g_mb;
uint16_t g_last_known_level = 100;
uint16_t g_last_known_bypass_mode = 0;
bool g_server_started = false;
bool g_enabled = true;
uint16_t g_current_port = 0;

// Von onConnect/onDisconnect (laufen innerhalb g_mb.task() auf Core 0, unter g_mb_mutex) gesetzt;
// wird in modbus_server_module_tick() auf Core 1 ausgewertet, damit log_page_add() (LVGL/String,
// nicht threadsicher) nie von Core 0 aus aufgerufen wird.
volatile bool g_pending_client_connect_log = false;
volatile bool g_pending_client_disconnect_log = false;
IPAddress g_pending_client_ip;

// g_mb wird von zwei Tasks auf unterschiedlichen Cores angefasst (Core 0: task()/Netzwerk-I/O,
// Core 1: Register-Abgleich/GUI-Anwendung) -> alle Zugriffe auf g_mb muessen dieses Mutex halten.
SemaphoreHandle_t g_mb_mutex = nullptr;
constexpr TickType_t kMbMutexWaitTicks = pdMS_TO_TICKS(50);

bool is_valid_ventilation_level(int level)
{
    for (int candidate : kValidVentilationLevels) {
        if (candidate == level) {
            return true;
        }
    }
    return false;
}

uint16_t float_to_scaled_register(float value, float scale)
{
    long scaled = lround(static_cast<double>(value) * scale);
    if (scaled > 32767) {
        scaled = 32767;
    }
    if (scaled < -32768) {
        scaled = -32768;
    }
    return static_cast<uint16_t>(static_cast<int16_t>(scaled));
}

uint16_t temperature_to_register(const String &value)
{
    if (!temp_string_has_digit(value)) {
        return kInvalidTempRegister;
    }
    return float_to_scaled_register(value.toFloat(), 10.0f);
}

// Wird von der Library synchron innerhalb von g_mb.task() aufgerufen, sobald ein neuer
// TCP-Client akzeptiert wurde; muss true zurueckgeben, damit die Verbindung angenommen wird.
bool on_modbus_client_connect(IPAddress ip)
{
    g_pending_client_ip = ip;
    g_pending_client_connect_log = true;
    return true;
}

bool on_modbus_client_disconnect(IPAddress ip)
{
    (void)ip; // Library uebergibt hier immer IPADDR_NONE, keine echte Client-IP verfuegbar.
    g_pending_client_disconnect_log = true;
    return true;
}

// Registriert alle Hreg/Ireg neu - noetig nach jedem (Re-)Aufbau von g_mb, da die Register an
// die jeweilige ModbusIP-Instanz gebunden sind.
void register_all_registers()
{
    g_mb.addHreg(kHoldingAddrVentilationLevel, g_last_known_level);
    g_mb.addHreg(kHoldingAddrBypassMode, g_last_known_bypass_mode);
    // Externe Sensorwerte (von Fremdsystem beschreibbar); -32768 = ungueltig/kein Wert.
    g_mb.addHreg(kHoldingAddrExtHumidity, kInvalidTempRegister);
    g_mb.addHreg(kHoldingAddrExtCo2, kInvalidTempRegister);
    g_mb.addHreg(kHoldingAddrExtTempOutside, kInvalidTempRegister);

    g_mb.addIreg(kInputAddrIntakePercent, 0);
    g_mb.addIreg(kInputAddrExhaustPercent, 0);
    g_mb.addIreg(kInputAddrBypassStatus, 0);
    g_mb.addIreg(kInputAddrTempSupply, 0);
    g_mb.addIreg(kInputAddrTempExtract, 0);
    g_mb.addIreg(kInputAddrTempExhaust, 0);
    g_mb.addIreg(kInputAddrTempOutside, 0);
    g_mb.addIreg(kInputAddrFilterDays, 0);
    g_mb.addIreg(kInputAddrFilterPercent, 0);
    g_mb.addIreg(kInputAddrPowerW, 0);
    g_mb.addIreg(kInputAddrMonthKwh, 0);

    // Muss nach jedem (Re-)Aufbau von g_mb erneut registriert werden, da die Callbacks an die
    // jeweilige ModbusIP-Instanz gebunden sind (gehen bei Placement-New sonst verloren).
    g_mb.onConnect(on_modbus_client_connect);
    g_mb.onDisconnect(on_modbus_client_disconnect);
}

// modbus-esp8266 (4.1.0) bietet keine oeffentliche Methode, den TCP-Server einzeln zu stoppen/neu
// zu binden - der einzige saubere Weg ist, die komplette ModbusIP-Instanz zu zerstoeren und per
// Placement-New neu aufzubauen (Destruktor schliesst Socket + Client-Verbindungen). Muss unter
// g_mb_mutex aufgerufen werden.
void stop_server_if_running()
{
    if (!g_server_started) {
        return;
    }
    g_mb.~ModbusIP();
    new (&g_mb) ModbusIP();
    register_all_registers();
    g_server_started = false;
}

// Vergleicht die Holding-Register mit dem zuletzt bekannten Stand; wendet echte Aenderungen
// (von einem Modbus-Client geschrieben) auf die bestehenden Modul-APIs an. Ungueltige Werte
// werden auf den letzten gueltigen Stand zurueckgesetzt.
void apply_pending_holding_writes()
{
    if (xSemaphoreTake(g_mb_mutex, kMbMutexWaitTicks) != pdTRUE) {
        return;
    }
    uint16_t level_value = g_mb.Hreg(kHoldingAddrVentilationLevel);
    uint16_t bypass_value = g_mb.Hreg(kHoldingAddrBypassMode);
    xSemaphoreGive(g_mb_mutex);

    if (level_value != g_last_known_level) {
        if (is_valid_ventilation_level(static_cast<int>(level_value))) {
            gui_set_ventilation_level_external(static_cast<int>(level_value));
            g_last_known_level = level_value;
        } else if (xSemaphoreTake(g_mb_mutex, kMbMutexWaitTicks) == pdTRUE) {
            g_mb.Hreg(kHoldingAddrVentilationLevel, g_last_known_level);
            xSemaphoreGive(g_mb_mutex);
        }
    }

    if (bypass_value != g_last_known_bypass_mode) {
        if (bypass_value <= 2) {
            bypass_filter_module_set_mode(static_cast<BypassMode>(bypass_value));
            g_last_known_bypass_mode = bypass_value;
        } else if (xSemaphoreTake(g_mb_mutex, kMbMutexWaitTicks) == pdTRUE) {
            g_mb.Hreg(kHoldingAddrBypassMode, g_last_known_bypass_mode);
            xSemaphoreGive(g_mb_mutex);
        }
    }
}

// Uebernimmt extern (per Holding-Register) bereitgestellte Sensorwerte:
//   - Feuchtigkeit (Hreg 2) / CO2 (Hreg 3): nur wenn der jeweilige lokale Sensor nicht bestueckt ist.
// Hreg 4 (Ext. Aussenlufttemperatur) ist KEIN Fallback fuer den internen Sensor, sondern wird nur
// vom Sommer-Abschaltungs-Modul ausgewertet (siehe modbus_server_module_get_ext_outside_temp_c).
// -32768 bedeutet "kein gueltiger externer Wert" und wird ignoriert.
void apply_external_sensor_inputs()
{
    if (xSemaphoreTake(g_mb_mutex, kMbMutexWaitTicks) != pdTRUE) {
        return;
    }
    int16_t ext_humidity = static_cast<int16_t>(g_mb.Hreg(kHoldingAddrExtHumidity));
    int16_t ext_co2 = static_cast<int16_t>(g_mb.Hreg(kHoldingAddrExtCo2));
    xSemaphoreGive(g_mb_mutex);

    if (!sensor_settings_is_humidity_present() && ext_humidity != -32768) {
        temperature_page_set_moisture_percent(static_cast<float>(ext_humidity));
    }
    if (!sensor_settings_is_co2_present() && ext_co2 != -32768) {
        temperature_page_set_co2_ppm(static_cast<float>(ext_co2));
    }
}

void refresh_registers(int intake_percent, int exhaust_percent)
{
    // Alle read-only Werte werden zuerst aus den jeweiligen Modulen gelesen (kein g_mb-Zugriff
    // noetig dafuer), erst danach wird das Mutex kurz gehalten, um sie in g_mb zu schreiben.
    uint16_t current_level = static_cast<uint16_t>(gui_get_selected_ventilation_level());
    const BypassFilterState &bypass_state = bypass_filter_module_get_state();
    uint16_t current_bypass_mode = static_cast<uint16_t>(bypass_state.mode);

    int bypass_status_code = 0;
    if (bypass_state.status_bypass == "OFFEN") {
        bypass_status_code = 1;
    } else if (bypass_state.bypass_moving) {
        // "SCHLIESSE" = faehrt zu (2), andernfalls faehrt auf (3)
        bypass_status_code = (bypass_state.status_bypass == "SCHLIESSE") ? 2 : 3;
    }

    const TemperaturePageSensorValues &temps = temperature_page_get_values();
    const EnergyPageOutputs &energy = energy_page_get_outputs();
    uint16_t temp_supply = temperature_to_register(temps.temperature_supply_air);
    uint16_t temp_extract = temperature_to_register(temps.temperature_extract_air);
    uint16_t temp_exhaust = temperature_to_register(temps.temperature_exhaust_air);
    uint16_t temp_outside = temperature_to_register(temps.temperature_outside_air);
    uint16_t filter_days = static_cast<uint16_t>(bypass_state.filter_life_days.toInt());
    uint16_t filter_percent = static_cast<uint16_t>(bypass_state.filter_life_percent.toInt());
    uint16_t power_w = float_to_scaled_register(energy.realtime_power_w.toFloat(), 10.0f);
    uint16_t month_kwh = float_to_scaled_register(energy.monthly_consumption_kwh.toFloat(), 10.0f);

    if (xSemaphoreTake(g_mb_mutex, kMbMutexWaitTicks) != pdTRUE) {
        return;
    }

    // Haelt die Holding-Register auch synchron, wenn die Stufe/der Modus ueber die UI/Zeitplan
    // geaendert wurde (nicht per Modbus-Schreibzugriff).
    if (current_level != g_last_known_level) {
        g_mb.Hreg(kHoldingAddrVentilationLevel, current_level);
        g_last_known_level = current_level;
    }
    if (current_bypass_mode != g_last_known_bypass_mode) {
        g_mb.Hreg(kHoldingAddrBypassMode, current_bypass_mode);
        g_last_known_bypass_mode = current_bypass_mode;
    }

    g_mb.Ireg(kInputAddrIntakePercent, static_cast<uint16_t>(intake_percent));
    g_mb.Ireg(kInputAddrExhaustPercent, static_cast<uint16_t>(exhaust_percent));
    g_mb.Ireg(kInputAddrBypassStatus, static_cast<uint16_t>(bypass_status_code));
    g_mb.Ireg(kInputAddrTempSupply, temp_supply);
    g_mb.Ireg(kInputAddrTempExtract, temp_extract);
    g_mb.Ireg(kInputAddrTempExhaust, temp_exhaust);
    g_mb.Ireg(kInputAddrTempOutside, temp_outside);
    g_mb.Ireg(kInputAddrFilterDays, filter_days);
    g_mb.Ireg(kInputAddrFilterPercent, filter_percent);
    g_mb.Ireg(kInputAddrPowerW, power_w);
    g_mb.Ireg(kInputAddrMonthKwh, month_kwh);

    xSemaphoreGive(g_mb_mutex);
}

} // namespace

void modbus_server_module_init()
{
    g_mb_mutex = xSemaphoreCreateMutex();
    register_all_registers();
}

// Wird sowohl beim Boot als auch live bei jeder Aenderung im "Auto"-Tab aufgerufen; wendet Port-
// und Enabled-Aenderungen sofort an (kein Neustart des Geraets noetig).
void modbus_server_module_apply_settings(uint16_t port, bool enabled)
{
    if (xSemaphoreTake(g_mb_mutex, kMbMutexWaitTicks) != pdTRUE) {
        return;
    }

    if (!enabled) {
        stop_server_if_running();
        g_enabled = false;
        xSemaphoreGive(g_mb_mutex);
        return;
    }

    if (g_server_started && port != g_current_port) {
        stop_server_if_running(); // erzwingt unten den Neuaufbau mit dem geaenderten Port
    }

    if (!g_server_started) {
        g_mb.server(port);
        g_server_started = true;
        g_current_port = port;
    }

    g_enabled = true;
    xSemaphoreGive(g_mb_mutex);
}

// Reines Netzwerk-I/O (TCP Accept/Read/Write) - laeuft auf Core 0, damit Core 1 (GUI/Regelung)
// nicht durch Socket-Wartezeiten gebremst wird. Beruehrt keine LVGL/UI-Strukturen.
void modbus_server_module_network_tick(uint32_t now_ms)
{
    (void)now_ms;
    if (!g_enabled || !g_server_started) {
        return;
    }
    if (xSemaphoreTake(g_mb_mutex, kMbMutexWaitTicks) != pdTRUE) {
        return;
    }
    g_mb.task();
    xSemaphoreGive(g_mb_mutex);
}

// Register-Abgleich + Anwenden von Schreibzugriffen auf GUI/Modul-APIs - bleibt auf Core 1,
// da gui_set_ventilation_level_external() LVGL-Objekte anfasst (LVGL ist nicht threadsicher).
void modbus_server_module_tick(uint32_t now_ms, int intake_percent, int exhaust_percent)
{
    (void)now_ms;
    apply_pending_holding_writes();
    apply_external_sensor_inputs();
    refresh_registers(intake_percent, exhaust_percent);

    bool connect_pending = false;
    bool disconnect_pending = false;
    IPAddress client_ip;
    if (xSemaphoreTake(g_mb_mutex, kMbMutexWaitTicks) == pdTRUE) {
        connect_pending = g_pending_client_connect_log;
        disconnect_pending = g_pending_client_disconnect_log;
        client_ip = g_pending_client_ip;
        g_pending_client_connect_log = false;
        g_pending_client_disconnect_log = false;
        xSemaphoreGive(g_mb_mutex);
    }

    if (connect_pending) {
        log_page_add("MODBUS-Client verbunden: " + client_ip.toString());
    }
    if (disconnect_pending) {
        log_page_add("MODBUS-Client getrennt.");
    }
}

bool modbus_server_module_get_ext_outside_temp_c(float &out_c)
{
    if (g_mb_mutex == nullptr) {
        return false;
    }
    if (xSemaphoreTake(g_mb_mutex, kMbMutexWaitTicks) != pdTRUE) {
        return false;
    }
    int16_t raw = static_cast<int16_t>(g_mb.Hreg(kHoldingAddrExtTempOutside));
    xSemaphoreGive(g_mb_mutex);

    if (raw == -32768) {
        return false;
    }
    out_c = static_cast<float>(raw) / 10.0f;
    return true;
}
