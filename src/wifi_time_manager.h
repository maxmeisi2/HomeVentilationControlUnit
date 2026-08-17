#ifndef WIFI_TIME_MANAGER_H
#define WIFI_TIME_MANAGER_H

#include <Arduino.h>

void wifi_time_manager_init();
void wifi_time_manager_tick(uint32_t now_ms);

// Fuer die Uhrzeit-Einstellungsseite (src/clock_settings_page.cpp):
void wifi_time_manager_set_ntp_enabled(bool enabled);
void wifi_time_manager_apply_timezone(const String &posix_tz);
void wifi_time_manager_adjust_system_time_seconds(int32_t delta_seconds);

#endif
