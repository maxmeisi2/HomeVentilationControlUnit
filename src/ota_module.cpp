#include "ota_module.h"

#include <ArduinoOTA.h>
#include <WiFi.h>

#include "log_page.h"

namespace {

// mDNS-Name: Update per `--upload-port hvac-lueftung.local`.
constexpr const char *kOtaHostname = "hvac-lueftung";
// Optionales OTA-Passwort (leer = kein Passwort). Fuer Betrieb im Heimnetz empfohlen zu setzen.
constexpr const char *kOtaPassword = "";

bool g_callbacks_registered = false;
bool g_ota_started = false;

void register_callbacks_if_needed()
{
    if (g_callbacks_registered) {
        return;
    }
    g_callbacks_registered = true;

    ArduinoOTA.onStart([]() {
        log_page_add("OTA-Update gestartet - bitte warten.");
    });
    ArduinoOTA.onEnd([]() {
        log_page_add("OTA-Update abgeschlossen, Neustart.");
    });
    ArduinoOTA.onError([](ota_error_t error) {
        log_page_add("OTA-Fehler (" + String(static_cast<int>(error)) + ").");
    });
}

} // namespace

void ota_module_init()
{
    ArduinoOTA.setHostname(kOtaHostname);
    if (kOtaPassword[0] != '\0') {
        ArduinoOTA.setPassword(kOtaPassword);
    }
    register_callbacks_if_needed();
}

void ota_module_tick(uint32_t now_ms)
{
    (void)now_ms;

    if (WiFi.status() != WL_CONNECTED) {
        g_ota_started = false; // nach Reconnect erneut starten
        return;
    }

    if (!g_ota_started) {
        ArduinoOTA.begin();
        g_ota_started = true;
        log_page_add("OTA bereit: " + WiFi.localIP().toString());
    }

    ArduinoOTA.handle();
}
