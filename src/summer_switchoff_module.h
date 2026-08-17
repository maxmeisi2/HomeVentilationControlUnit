#ifndef SUMMER_SWITCHOFF_MODULE_H
#define SUMMER_SWITCHOFF_MODULE_H

#include <stdint.h>

// "Temperaturpause" (Sommer-Abschaltung): haelt bei zu warmer externer Aussenluft alle Luefter
// auf Stufe 0. Steuerung ueber Schalter sw_activate_summer_switchoff, Signalisierung ueber
// indicator_heat. Externe Aussenlufttemperatur kommt aus Modbus-Holding-Register 4.
void summer_switchoff_module_init();

// Aktualisiert Zustand + Indikator und liefert true, solange die Luefter pausiert werden sollen.
bool summer_switchoff_is_pause_active();

// True, wenn die Temperaturpause (indicator_heat) aktiv ist. Ohne Neuberechnung, nur Zustand.
bool summer_switchoff_indicator_is_active();

#endif
