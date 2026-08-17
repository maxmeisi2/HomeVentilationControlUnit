#ifndef DISPLAY_SETTINGS_PAGE_H
#define DISPLAY_SETTINGS_PAGE_H

#include <stdint.h>

void display_settings_page_init();

// Von der Backlight-Dimming-Logik (main_include.h) gelesene Laufzeitwerte:
uint8_t display_settings_get_dim_min_percent(); // Ziel-Helligkeit im gedimmten Zustand (0..98 %)
uint32_t display_settings_get_dim_delay_ms();   // Inaktivitaet bis zum Abdimmen (ms)
bool display_settings_is_blackout_active_now();  // true, wenn das Display gerade komplett aus sein soll

#endif
