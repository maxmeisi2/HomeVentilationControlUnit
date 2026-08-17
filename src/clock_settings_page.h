#ifndef CLOCK_SETTINGS_PAGE_H
#define CLOCK_SETTINGS_PAGE_H

#include <Arduino.h>
#include <stdint.h>

// Kapselt den "Uhrzeit"-Tab in den Einstellungen: manuelle Stunde/Minute +/-,
// Zeitzonen-Auswahl (UTC-12..+14), Zeitquelle (Zeitserver/NTP vs. manuell) und
// automatische EU-Sommerzeit.
void clock_settings_page_init();
void clock_settings_page_tick(uint32_t now_ms);

#endif
