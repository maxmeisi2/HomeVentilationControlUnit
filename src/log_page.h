#ifndef LOG_PAGE_H
#define LOG_PAGE_H

#include <Arduino.h>

// Kapselt den "Log"-Tab in den Einstellungen (txt_log_view): zeigt die letzten 100
// Logmeldungen mit Zeitstempel an (aelteste oben, neueste unten, Ansicht scrollt automatisch mit).
void log_page_init();
void log_page_add(const String &message);

#endif
