#include "intercom_sensor_module.h"

#include "sensor_settings_page.h"
#include "summer_switchoff_module.h"
#include "temperature_page.h"

namespace {

constexpr uint32_t kIntercomSensorPollIntervalMs = 750;
// Kommunikationsfehler erst nach 5s Dauerfehler signalisieren; als beendet gilt er, wenn 2s lang
// (> Poll-Intervall) kein Fehler mehr auftritt. So loesen kurze Aussetzer keine Anzeige aus.
constexpr uint32_t kErrorOnsetDelayMs = 5000;
constexpr uint32_t kErrorClearMs = 2000;

struct NtcCalibrationPoint {
    float temperature_c;
    float resistance_ohm;
};

constexpr NtcCalibrationPoint kNtcCalibrationTable[] = {
    {-40.0f, 336500.0f},
    {-35.0f, 242700.0f},
    {-30.0f, 177000.0f},
    {-25.0f, 130400.0f},
    {-20.0f, 97100.0f},
    {-15.0f, 72900.0f},
    {-10.0f, 55300.0f},
    {-5.0f, 42300.0f},
    {0.0f, 32650.0f},
    {5.0f, 25400.0f},
    {10.0f, 19900.0f},
    {15.0f, 15710.0f},
    {20.0f, 12490.0f},
    {25.0f, 10000.0f},
    {30.0f, 8057.0f},
    {35.0f, 6531.0f},
    {40.0f, 5327.0f},
    {45.0f, 4369.0f},
    {50.0f, 3603.0f},
    {55.0f, 2986.0f},
    {60.0f, 2488.0f}
};
constexpr size_t kNtcCalibrationCount = sizeof(kNtcCalibrationTable) / sizeof(kNtcCalibrationTable[0]);

// Gemessener NTC-Widerstand liegt systematisch zu niedrig (Anzeige ~3-4 C zu hoch); aus drei
// Referenzmessungen ergibt sich ein nahezu konstanter Faktor. Skaliert den Widerstand vor der
// Tabellensuche, damit die Korrektur ueber den gesamten Temperaturbereich gueltig bleibt.
constexpr float kNtcResistanceCalibrationScale = 1.169f;

uint8_t g_sensor_poll_step = 0;
uint32_t g_last_sensor_request_ms = 0;
uint32_t g_error_streak_start_ms = 0;
uint32_t g_last_error_ms = 0;
bool g_error_streak_active = false;
String g_last_error_text;

String describe_request(const String &request)
{
    if (request.startsWith("get resistor ")) {
        int index = request.substring(13).toInt();
        switch (index) {
            case 0: return "Abluft-Temperatur";
            case 1: return "Aussenluft-Temperatur";
            case 2: return "Fortluft-Temperatur";
            case 3: return "Zuluft-Temperatur";
            default: return "Temperaturkanal " + String(index);
        }
    }
    if (request.startsWith("get sensor ")) {
        int index = request.substring(11).toInt();
        switch (index) {
            case 0: return "Feuchtigkeitssensor";
            case 1: return "CO2-Sensor";
            default: return "Sensor " + String(index);
        }
    }
    if (request.length() > 0) {
        return request;
    }
    return "Unbekannt";
}

String describe_result_code(IntercomResultCode code)
{
    switch (code) {
        case IntercomResultCode::Fail: return "Fehlerantwort vom Geraet";
        case IntercomResultCode::Timeout: return "Zeitueberschreitung (keine Antwort)";
        case IntercomResultCode::InvalidResponse: return "ungueltige Antwort";
        case IntercomResultCode::Busy: return "Bus belegt";
        default: return "Fehler";
    }
}

void signal_error(uint32_t now_ms, const String &detail)
{
    // Neuer Fehler-Streak, wenn seit dem letzten Fehler zu viel Zeit vergangen ist.
    if (!g_error_streak_active || (now_ms - g_last_error_ms) > kErrorClearMs) {
        g_error_streak_start_ms = now_ms;
        g_error_streak_active = true;
    }
    g_last_error_ms = now_ms;
    g_last_error_text = detail;
}

float ntc_resistance_to_temperature_c(float resistance_ohm)
{
    if (resistance_ohm <= 0.0f) {
        return kNtcCalibrationTable[0].temperature_c;
    }

    if (resistance_ohm >= kNtcCalibrationTable[0].resistance_ohm) {
        return kNtcCalibrationTable[0].temperature_c;
    }

    if (resistance_ohm <= kNtcCalibrationTable[kNtcCalibrationCount - 1].resistance_ohm) {
        return kNtcCalibrationTable[kNtcCalibrationCount - 1].temperature_c;
    }

    for (size_t i = 0; i + 1 < kNtcCalibrationCount; ++i) {
        const NtcCalibrationPoint &p1 = kNtcCalibrationTable[i];
        const NtcCalibrationPoint &p2 = kNtcCalibrationTable[i + 1];

        if (resistance_ohm <= p1.resistance_ohm && resistance_ohm >= p2.resistance_ohm) {
            float ratio = (resistance_ohm - p1.resistance_ohm) / (p2.resistance_ohm - p1.resistance_ohm);
            return p1.temperature_c + ratio * (p2.temperature_c - p1.temperature_c);
        }
    }

    return kNtcCalibrationTable[kNtcCalibrationCount - 1].temperature_c;
}

void poll_intercom_sensors(IntercomModule &intercom, uint32_t now_ms)
{
    if ((now_ms - g_last_sensor_request_ms) < kIntercomSensorPollIntervalMs) {
        return;
    }

    if (intercom.queued_count() > 4) {
        return;
    }

    bool queued = false;
    switch (g_sensor_poll_step) {
        case 0:
            queued = intercom.request_resistor(0);
            break;
        case 1:
            queued = intercom.request_resistor(1);
            break;
        case 2:
            queued = intercom.request_resistor(2);
            break;
        case 3:
            if (!sensor_settings_is_temperature_supply_air_present()) {
                g_sensor_poll_step = static_cast<uint8_t>((g_sensor_poll_step + 1) % 6);
                return; // nicht bestueckten Zuluft-Temperatursensor ueberspringen
            }
            queued = intercom.request_resistor(3);
            break;
        case 4:
            if (!sensor_settings_is_humidity_present()) {
                g_sensor_poll_step = static_cast<uint8_t>((g_sensor_poll_step + 1) % 6);
                return; // nicht bestueckten Feuchtigkeitssensor ueberspringen
            }
            queued = intercom.request_sensor(0);
            break;
        case 5:
            if (!sensor_settings_is_co2_present()) {
                g_sensor_poll_step = static_cast<uint8_t>((g_sensor_poll_step + 1) % 6);
                return; // nicht bestueckten CO2-Sensor ueberspringen
            }
            queued = intercom.request_sensor(1);
            break;
        default:
            g_sensor_poll_step = 0;
            return;
    }

    if (!queued) {
        return;
    }

    g_last_sensor_request_ms = now_ms;
    g_sensor_poll_step = static_cast<uint8_t>((g_sensor_poll_step + 1) % 6);
}

void process_intercom_responses(IntercomModule &intercom, uint32_t now_ms)
{
    IntercomResponse response;
    while (intercom.read_response(response)) {
        bool is_get_request = response.request.startsWith("get ");
        bool is_get_error =
            response.code == IntercomResultCode::Fail ||
            response.code == IntercomResultCode::Timeout ||
            response.code == IntercomResultCode::InvalidResponse;
        if (is_get_request && is_get_error) {
            signal_error(now_ms, describe_request(response.request) + ": " + describe_result_code(response.code));

            if (response.request.startsWith("get resistor ")) {
                int index = response.request.substring(13).toInt();
                switch (index) {
                    case 0:
                        temperature_page_set_temperature_extract_air_invalid();
                        break;
                    case 1:
                        if (!summer_switchoff_indicator_is_active()) {
                            temperature_page_set_temperature_outside_air_invalid();
                        }
                        break;
                    case 2:
                        temperature_page_set_temperature_exhaust_air_invalid();
                        break;
                    case 3:
                        temperature_page_set_temperature_supply_air_invalid();
                        break;
                    default:
                        break;
                }
            } else if (response.request.startsWith("get sensor ")) {
                int index = response.request.substring(11).toInt();
                if (index == 0) {
                    temperature_page_set_moisture_invalid();
                } else if (index == 1) {
                    temperature_page_set_co2_invalid();
                }
            }
        }

        if (response.code != IntercomResultCode::Ok || !response.has_value) {
            continue;
        }

        if (response.request.startsWith("get resistor ")) {
            int index = response.request.substring(13).toInt();
            float resistance_ohm = response.value;

            // Some firmware variants return kOhm values for resistor channels.
            if (resistance_ohm > 0.0f && resistance_ohm < 500.0f) {
                resistance_ohm *= 1000.0f;
            }

            resistance_ohm *= kNtcResistanceCalibrationScale;

            if (resistance_ohm > 500000.0f) {
                signal_error(now_ms, describe_request(response.request) + ": Sensor offen/nicht angeschlossen");
                switch (index) {
                    case 0:
                        temperature_page_set_temperature_extract_air_invalid();
                        break;
                    case 1:
                        if (!summer_switchoff_indicator_is_active()) {
                            temperature_page_set_temperature_outside_air_invalid();
                        }
                        break;
                    case 2:
                        temperature_page_set_temperature_exhaust_air_invalid();
                        break;
                    case 3:
                        temperature_page_set_temperature_supply_air_invalid();
                        break;
                    default:
                        break;
                }
                continue;
            }

            float temperature_c = ntc_resistance_to_temperature_c(resistance_ohm);
            switch (index) {
                case 0:
                    temperature_page_set_temperature_extract_air_c(temperature_c);
                    break;
                case 1:
                    // Bei aktiver Temperaturpause zeigt der externe Sensor die Aussenluft an.
                    if (!summer_switchoff_indicator_is_active()) {
                        temperature_page_set_temperature_outside_air_c(temperature_c);
                    }
                    break;
                case 2:
                    temperature_page_set_temperature_exhaust_air_c(temperature_c);
                    break;
                case 3:
                    temperature_page_set_temperature_supply_air_c(temperature_c);
                    break;
                default:
                    break;
            }
            continue;
        }

        if (response.request.startsWith("get sensor ")) {
            int index = response.request.substring(11).toInt();
            if (index == 0) {
                temperature_page_set_moisture_percent(response.value);
            } else if (index == 1) {
                temperature_page_set_co2_ppm(response.value);
            }
        }
    }
}

} // namespace

void intercom_sensor_module_init()
{
    g_sensor_poll_step = 0;
    g_last_sensor_request_ms = 0;
    g_error_streak_start_ms = 0;
    g_last_error_ms = 0;
    g_error_streak_active = false;
    g_last_error_text = "";
}

void intercom_sensor_module_tick(IntercomModule &intercom, uint32_t now_ms)
{
    process_intercom_responses(intercom, now_ms);
    poll_intercom_sensors(intercom, now_ms);
}

bool intercom_sensor_module_is_error_active(uint32_t now_ms)
{
    if (!g_error_streak_active) {
        return false;
    }
    if ((now_ms - g_last_error_ms) > kErrorClearMs) {
        g_error_streak_active = false; // Fehler liegt nicht mehr an
        return false;
    }
    // Erst signalisieren, wenn der Fehler mindestens 5s ununterbrochen anliegt.
    return (now_ms - g_error_streak_start_ms) >= kErrorOnsetDelayMs;
}

const char *intercom_sensor_module_get_last_error()
{
    return g_last_error_text.c_str();
}
