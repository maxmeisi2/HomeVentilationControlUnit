#ifndef SENSOR_SETTINGS_PAGE_H
#define SENSOR_SETTINGS_PAGE_H

// Verwaltet die "Ext"-Registerkarte mit den Schaltern zur Sensor-Bestueckung.
// Je nach Geraeteversion sind einzelne Sensoren nicht verbaut; die Schalter
// legen fest, welche Messwerte abgefragt und angezeigt werden.
void sensor_settings_page_init();

bool sensor_settings_is_temperature_supply_air_present();
bool sensor_settings_is_humidity_present();
bool sensor_settings_is_co2_present();

#endif
