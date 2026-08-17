#ifndef MODBUS_SERVER_MODULE_H
#define MODBUS_SERVER_MODULE_H

#include <Arduino.h>
#include <stdint.h>

// Registerlayout Modbus-TCP (Port 502):
// Holding (FC03 lesen / FC06,FC10 schreiben), Adresse 0..4:
//   0: Lueftungsstufe (0=Aus,1=Nacht,2=Eco,3=Normal,4=Boost,5=Party,100=Auto)
//   1: Bypass-Modus (0=Auto,1=Manuell Zu,2=Manuell Auf)
//   2: Ext. Feuchtigkeit (%RH) - Fallback, wenn Feuchtigkeitssensor nicht bestueckt
//   3: Ext. CO2 (ppm)          - Fallback, wenn CO2-Sensor nicht bestueckt
//   4: Ext. Aussenlufttemp. x10 C (signed) - Fallback, wenn lokaler Messwert ungueltig
//      (Register 2..4: von extern beschreibbar; 0x8000 = -32768 = kein gueltiger Wert / ignorieren)
// Input (FC04, nur lesen), Adresse 0..10:
//   0: Zuluft-Ist (%)          1: Abluft-Ist (%)
//   2: Bypass-Status (0=Zu,1=Auf,2=Faehrt zu,3=Faehrt auf)
//   3: Temp. Zuluft x10 C      4: Temp. Abluft x10 C
//   5: Temp. Fortluft x10 C    6: Temp. Aussenluft x10 C
//      (Temperaturen: signed int16; 0x8000 = -32768 bedeutet "kein gueltiger Messwert / Sensorfehler")
//   7: Filter-Restlaufzeit (Tage)   8: Filter (%)
//   9: Leistung x10 W          10: Verbrauch/Monat x10 kWh

void modbus_server_module_init();
// Wendet Port/Enabled aus den Einstellungen an (src/modbus_settings_page.cpp): startet den
// TCP-Server einmalig, sobald enabled=true (Port danach nur per Neustart aenderbar).
void modbus_server_module_apply_settings(uint16_t port, bool enabled);
// Netzwerk-I/O (TCP), fuer Core 0 gedacht - kein LVGL/GUI-Zugriff.
void modbus_server_module_network_tick(uint32_t now_ms);
// Register-Abgleich + Anwenden von Schreibzugriffen auf GUI/Modul-APIs, bleibt auf Core 1.
void modbus_server_module_tick(uint32_t now_ms, int intake_percent, int exhaust_percent);

// Liefert die extern vorgegebene Aussenlufttemperatur (Holding-Register 4, x10 C) in Grad C.
// Rueckgabe false, wenn kein gueltiger Wert vorliegt (-32768).
bool modbus_server_module_get_ext_outside_temp_c(float &out_c);

#endif
