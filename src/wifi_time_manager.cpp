#include "wifi_time_manager.h"

#include <SensorRtcHelper.hpp>
#include <WiFi.h>
#include <Wire.h>
#include <time.h>
#include <esp_sntp.h>

#include "log_page.h"

namespace {

enum class TimeSyncStage {
    Idle,
    Gateway,
    Fallback,
    Done
};

static SensorRtcHelper g_rtc;
static bool g_rtc_available = false;
static TimeSyncStage g_time_sync_stage = TimeSyncStage::Idle;
static wl_status_t g_last_wifi_status = WL_DISCONNECTED;
static bool g_time_synced_this_connection = false;
static uint32_t g_time_sync_started_ms = 0;
static String g_gateway_ntp_server;
static bool g_ntp_enabled = true;
static uint32_t g_last_sync_success_ms = 0;
static bool g_has_synced_since_boot = false;
// Wird vom SNTP-Task gesetzt, sobald ein echtes Zeitpaket empfangen wurde.
static volatile bool g_ntp_time_received = false;

constexpr time_t kMinValidUnixTime = 1735689600; // 2025-01-01 00:00:00 UTC
constexpr uint32_t kGatewayNtpTimeoutMs = 5000;
constexpr uint32_t kFallbackNtpTimeoutMs = 12000;
constexpr uint32_t kDailyResyncIntervalMs = 24UL * 60UL * 60UL * 1000UL;
constexpr const char *kExternalNtpServer1 = "pool.ntp.org";
constexpr const char *kExternalNtpServer2 = "time.cloudflare.com";
constexpr const char *kTzCetCest = "CET-1CEST,M3.5.0/2,M10.5.0/3";

bool has_valid_system_time()
{
    return time(nullptr) >= kMinValidUnixTime;
}

void on_ntp_time_received(struct timeval *)
{
    g_ntp_time_received = true;
}

void sync_rtc_from_system_time()
{
    if (!g_rtc_available) {
        return;
    }

    time_t now = time(nullptr);
    if (now < kMinValidUnixTime) {
        return;
    }

    struct tm timeinfo;
    if (localtime_r(&now, &timeinfo) == nullptr) {
        return;
    }

    g_rtc.setDateTime(timeinfo);
    Serial.println("RTC mit Netzwerkzeit synchronisiert.");
    log_page_add("RTC mit Netzwerkzeit synchronisiert.");
}

void start_fallback_ntp_sync()
{
    g_ntp_time_received = false;
    configTzTime(kTzCetCest, kExternalNtpServer1, kExternalNtpServer2);
    g_time_sync_stage = TimeSyncStage::Fallback;
    g_time_sync_started_ms = millis();
    Serial.printf("NTP Fallback gestartet: %s, %s\n", kExternalNtpServer1, kExternalNtpServer2);
}

void start_gateway_ntp_sync()
{
    g_gateway_ntp_server = WiFi.gatewayIP().toString();
    if (g_gateway_ntp_server.isEmpty() || g_gateway_ntp_server == "0.0.0.0") {
        Serial.println("Gateway nicht verfuegbar, nutze externen NTP-Server.");
        start_fallback_ntp_sync();
        return;
    }

    g_ntp_time_received = false;
    configTzTime(kTzCetCest, g_gateway_ntp_server.c_str());
    g_time_sync_stage = TimeSyncStage::Gateway;
    g_time_sync_started_ms = millis();
    Serial.printf("Versuche NTP ueber Gateway: %s\n", g_gateway_ntp_server.c_str());
}

void process_time_sync(uint32_t now_ms)
{
    if (g_time_sync_stage == TimeSyncStage::Idle || g_time_sync_stage == TimeSyncStage::Done) {
        return;
    }

    // Erfolg nur bei echtem NTP-Paket, nicht schon bei per RTC-Restore plausibler Zeit.
    if (g_ntp_time_received && has_valid_system_time()) {
        sync_rtc_from_system_time();
        g_time_synced_this_connection = true;
        g_time_sync_stage = TimeSyncStage::Done;
        g_last_sync_success_ms = now_ms;
        g_has_synced_since_boot = true;
        Serial.println("Zeitquelle aktiv und RTC aktualisiert.");
        log_page_add("Zeitquelle aktiv und RTC aktualisiert.");
        return;
    }

    uint32_t timeout_ms = (g_time_sync_stage == TimeSyncStage::Gateway) ? kGatewayNtpTimeoutMs : kFallbackNtpTimeoutMs;
    if ((now_ms - g_time_sync_started_ms) <= timeout_ms) {
        return;
    }

    if (g_time_sync_stage == TimeSyncStage::Gateway) {
        Serial.println("Gateway liefert keine NTP-Zeit, wechsle auf externe Zeitserver.");
        start_fallback_ntp_sync();
        return;
    }

    Serial.println("NTP-Synchronisierung fehlgeschlagen.");
    log_page_add("NTP-Synchronisierung fehlgeschlagen.");
    g_time_sync_stage = TimeSyncStage::Done;
}

void init_rtc_module()
{
    g_rtc_available = g_rtc.begin(Wire);
    if (g_rtc_available) {
        Serial.printf("RTC erkannt: %s\n", g_rtc.getChipName());
    } else {
        Serial.println("RTC nicht gefunden.");
    }
}

// Stellt die Systemzeit beim Boot aus der RTC wieder her, damit auch ohne NTP
// (manueller Zeitmodus) nach einem Neustart eine sinnvolle Zeit vorliegt.
void restore_system_time_from_rtc()
{
    if (!g_rtc_available) {
        return;
    }

    struct tm timeinfo = {};
    g_rtc.getDateTime(&timeinfo);
    if ((timeinfo.tm_year + 1900) < 2020) {
        return;
    }

    timeinfo.tm_isdst = -1; // RTC liefert kein DST-Flag; mktime soll es selbst bestimmen.
    time_t restored = mktime(&timeinfo);
    if (restored < kMinValidUnixTime) {
        return;
    }

    struct timeval tv = { restored, 0 };
    settimeofday(&tv, nullptr);
    Serial.println("Systemzeit aus RTC wiederhergestellt.");
    log_page_add("Systemzeit aus RTC wiederhergestellt.");
}

void init_time_zone()
{
    setenv("TZ", kTzCetCest, 1);
    tzset();
    Serial.println("Zeitzone gesetzt: CET/CEST");
}

void init_ntp_sync_notification()
{
    sntp_set_time_sync_notification_cb(on_ntp_time_received);
}

} // namespace

void wifi_time_manager_init()
{
    init_time_zone();
    init_ntp_sync_notification();
    init_rtc_module();
    restore_system_time_from_rtc();

    g_time_sync_stage = TimeSyncStage::Idle;
    g_last_wifi_status = WL_DISCONNECTED;
    g_time_synced_this_connection = false;
    g_time_sync_started_ms = 0;
    g_gateway_ntp_server = "";
    g_last_sync_success_ms = 0;
    g_has_synced_since_boot = false;
}

void wifi_time_manager_tick(uint32_t now_ms)
{
    if (!g_ntp_enabled) {
        return;
    }

    wl_status_t current_status = WiFi.status();

    if (current_status != WL_CONNECTED) {
        g_time_synced_this_connection = false;
        g_time_sync_stage = TimeSyncStage::Idle;
        g_last_wifi_status = current_status;
        return;
    }

    bool connected_now = (g_last_wifi_status != WL_CONNECTED);
    g_last_wifi_status = current_status;

    if (connected_now) {
        g_time_synced_this_connection = false;
        g_time_sync_stage = TimeSyncStage::Idle;
        Serial.println("WLAN verbunden, starte Zeitsynchronisation.");
        log_page_add("WLAN verbunden, starte Zeitsynchronisation.");
    }

    // Taeglicher Re-Sync, auch ohne Reconnect, solange WLAN verbunden bleibt.
    if (g_time_sync_stage == TimeSyncStage::Done && g_has_synced_since_boot &&
        (now_ms - g_last_sync_success_ms) >= kDailyResyncIntervalMs) {
        Serial.println("Taegliche Zeitsynchronisation faellig.");
        g_time_synced_this_connection = false;
        g_time_sync_stage = TimeSyncStage::Idle;
    }

    // Bei jedem Boot/Reconnect UND beim taeglichen Re-Sync wird immer eine echte
    // Netzwerk-Zeitabfrage gestartet (kein Ueberspringen mehr bei bereits gueltiger Zeit).
    if (!g_time_synced_this_connection && g_time_sync_stage == TimeSyncStage::Idle) {
        start_gateway_ntp_sync();
    }

    process_time_sync(now_ms);
}

void wifi_time_manager_set_ntp_enabled(bool enabled)
{
    g_ntp_enabled = enabled;
    if (enabled) {
        g_time_sync_stage = TimeSyncStage::Idle;
        g_time_synced_this_connection = false;
    } else {
        g_time_sync_stage = TimeSyncStage::Done;
    }
}

void wifi_time_manager_apply_timezone(const String &posix_tz)
{
    setenv("TZ", posix_tz.c_str(), 1);
    tzset();
}

void wifi_time_manager_adjust_system_time_seconds(int32_t delta_seconds)
{
    time_t adjusted = time(nullptr) + delta_seconds;
    struct timeval tv = { adjusted, 0 };
    settimeofday(&tv, nullptr);
    sync_rtc_from_system_time();
}
